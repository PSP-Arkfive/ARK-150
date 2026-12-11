#include <string.h>
#include <strings.h>
#include <stdio.h>
#include <stdlib.h>
#include <pspsdk.h>
#include <pspctrl.h>

#include <cfwmacros.h>
#include <vshctrl.h>
#include <systemctrl.h>
#include <systemctrl_se.h>
#include <systemctrl_ark.h>

#include "isoreader.h"
#include "smallvid.h"

static int file_pos = 0;
static SceUID video_dd = -1;
static SceUID isovideo_fd = -1;
extern SceCtrlData *last_control_data;

static char* video_dir = "ms0:/VIDEO";
static char* isovideo_dir = "ms0:/ISO/VIDEO";

static void launch_umdvideo_mount(const char *path) {
    SceIoStat stat;
    int type;

    if (path == NULL)
        return;

    if (sceIoGetstat(path, &stat) < 0)
        return;

    type = vshDetectDiscType(path);

    if (type < 0)
        return;

    sctrlSESetUmdFile(path);
    sctrlSESetBootConfFileIndex(BOOT_MODE_VSHUMD);
    sctrlSESetDiscType(type);
    sctrlKernelExitVSH(NULL);
}

SceUID videoIoOpen(const char* file, u32 flags, u32 mode){
    SceUID res = sceIoOpen(file, flags, mode);

    if (res < 0){
        int k1 = pspSdkSetK1(0);
        char isopath[128]; strcpy(isopath, isovideo_dir);
        isopath[0] = file[0]; isopath[1] = file[1];
        char* filename = strrchr(file, '/');
        if (filename){
            strcat(isopath, filename);
            char* ext = strstr(isopath, ".mp4");
            if (ext){
                SceIoStat stat;
                strcpy(ext, ".iso");
                if (sceIoGetstat(isopath, &stat)>=0){
                    res = FAKE_UID;
                    file_pos = 0;
                    if (last_control_data){
                        u32 pad = last_control_data->Buttons;
                        if ((pad&PSP_CTRL_CROSS)==PSP_CTRL_CROSS || (pad&PSP_CTRL_CIRCLE)==PSP_CTRL_CIRCLE){
                            launch_umdvideo_mount(isopath);
                        }
                    }
                }
            }
        }
        pspSdkSetK1(k1);
    }

    return res;
}

SceUID videoIoDopen(const char* dir){
    SceUID res = sceIoDopen(dir);

    video_dir[0] = dir[0]; // adjust device (psp go)
    video_dir[1] = dir[1];
    if (strcasecmp(dir, video_dir) == 0) { // check if /VIDEO/ folder has been opened
        int k1 = pspSdkSetK1(0);
        isovideo_dir[0] = dir[0]; // adjust device (psp go)
        isovideo_dir[1] = dir[1];
        isovideo_fd = sceIoDopen(isovideo_dir); // open /ISO/VIDEO/ folder too
        pspSdkSetK1(k1);
        if (res < 0) res = FAKE_UID;
        video_dd = res;
    }

    return res;
}

int videoIoGetstat(const char* path, SceIoStat* stat){
    int res = sceIoGetstat(path, stat);

    if (res < 0){
        int k1 = pspSdkSetK1(0);
        char isopath[128]; strcpy(isopath, isovideo_dir);
        isopath[0] = path[0]; isopath[1] = path[1];
        char* filename = strrchr(path, '/');
        if (filename){
            strcat(isopath, filename);
            char* ext = strstr(isopath, ".mp4");
            if (ext){
                strcpy(ext, ".iso");
                res = sceIoGetstat(isopath, stat);
                if (res>=0){
                    stat->st_size = sizeof(smallvid);
                }
            }
        }
        pspSdkSetK1(k1);
    }

    return res;
}

int videoIoRead(SceUID fd, void* buf, u32 size){

    if (fd == FAKE_UID){
        memcpy(buf, &smallvid[file_pos], size);
        file_pos += size;
        return size;
    }

    int res = sceIoRead(fd, buf, size);
    return res;
}

int videoIoDread(SceUID fd, SceIoDirent *dir){
    int res = sceIoDread(fd, dir);

    if (res == 0 || fd == FAKE_UID){
        int k1 = pspSdkSetK1(0);
        res = sceIoDread(isovideo_fd, dir);
        if (res>0 && dir->d_name[0] != '.'){
            char* ext = strrchr(dir->d_name, '.');
            if (ext) strcpy(ext, ".mp4");
            if (dir->d_private){
                SceIoFatDirentPrivate *pri_dirent = dir->d_private;
                ext = strrchr(pri_dirent->l_name, '.');
                if (ext) strcpy(ext, ".mp4");
                ext = strrchr(pri_dirent->s_name, '.');
                if (ext) strcpy(ext, ".MP4");
            }
        }
        pspSdkSetK1(k1);
    }

    return res;
}

int videoIoClose(SceUID fd){
    return 0;
}

int videoIoDclose(SceUID fd){
    int res = sceIoDclose(fd);
    if (fd == video_dd){ // when closing /VIDEO/, close /ISO/VIDEO/ too
        if (isovideo_fd != fd){
            int k1 = pspSdkSetK1(0);
            sceIoDclose(isovideo_fd);
            pspSdkSetK1(k1);
        }
        video_dd = -1;
        isovideo_fd = -1;
    }
    return res;
}

SceOff videoIoLseek(SceUID fd, SceOff offset, int whence){
    switch (whence){
        case PSP_SEEK_SET: file_pos = offset; break;
        case PSP_SEEK_CUR: file_pos += offset; break;
        case PSP_SEEK_END: file_pos = sizeof(smallvid)-offset; break;
    }
    return file_pos;
}

// sceIoRemove for Video ISO
int videoRemove(const char * file){
    int res = sceIoRemove(file);

    if (res<0){ // failed, retry with Video ISO
        int k1 = pspSdkSetK1(0);
        char* filename;
        char path[256];
        // redirect file to /ISO/VIDEO/ folder
        isovideo_dir[0] = file[0]; isovideo_dir[1] = file[1]; // redirect device (psp go)
        strcpy(path, isovideo_dir);
        filename = strrchr(file, '/'); // find file name
        if (filename) strcat(path, filename);
        // find .mp4 extension
        filename = strstr(path, ".mp4");
        // replace with .iso
        if (filename) strcpy(filename, ".iso");
        // retry sceIoRemove
        res = sceIoRemove(path);
        pspSdkSetK1(k1);

        extern char mounted_iso[];
        if (res >= 0 && strcasecmp(mounted_iso, path) == 0){
            sctrlKernelExitVSH(NULL); // trigger reboot if we have deleted the currently mounted ISO
        }
    }

    return res;
}

int is_video_path(const char* path){
    return strncasecmp(path, "ms0:/VIDEO", 10) == 0 || strncasecmp(path, "ef0:/VIDEO", 10) == 0;
}

int is_video_file(SceUID fd){
    return fd == FAKE_UID;
}

int is_video_folder(SceUID dd){
    return dd == video_dd;
}