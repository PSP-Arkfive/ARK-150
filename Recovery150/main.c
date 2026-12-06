#include <string.h>
#include <pspsdk.h>
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <pspctrl.h>

#include <kubridge.h>
#include <systemctrl.h>
#include <systemctrl_se.h>
#include <systemctrl_ark.h>

#include "main.h"


#define SCREEN_WIDTH 58
#define SCREEN_HEIGHT 33 

#define printf pspDebugScreenPrintf

//STMOD_HANDLER previous;

PSP_MODULE_INFO("Recovery", PSP_MODULE_USER, 1, 0);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(4096);

ARKConfig ark_config;
CFWConfig config;

extern int proshell_main();


static int selected_choice(u32 choice) {
    switch (choice){
    case 0:
        proshell_main();
        return 1;
    case 1:
        loadSettings();
        settings_submenu();
        saveSettings();
        return 1;
    case 2:
        loadPlugins();
        plugins_submenu();
        savePlugins();
        return 1;
    case 3:
        pspDebugScreenSetXY(25, 30);
        printf("Good-bye ;-)");
        sceKernelDelayThread(100000);
        return 0;
    }
    return 1;
}

static void draw(char** options, int size, int dir){
    pspDebugScreenSetXY(0, 1);
    pspDebugScreenSetTextColor(0xFFD800);
    printf("********************************************************************");

    pspDebugScreenSetXY(0, 2);
    printf("* ARK Recovery Menu *                                              *");
    pspDebugScreenSetXY(0, 3);
    printf("*********************                                              *");
    pspDebugScreenSetXY(0, 4);
    printf("*                                                                  *");

    for (int i=0; i<=size; i++){
        pspDebugScreenSetTextColor(0xFFD800);
        pspDebugScreenSetXY(0, 5 + 2*i);
        printf("* ");
        if (dir != i){
            pspDebugScreenSetTextColor(0xFFFFFF);
        }
        printf(options[i]);
        pspDebugScreenSetTextColor(0xFFD800);
        int len = strlen(options[i])+2;
        int padding = 67 - len;
        for (int j=0; j<padding; j++) printf(" ");
        printf("*");

        pspDebugScreenSetXY(0, 6 + 2*i);            
        printf("*                                                                  *");
    }

    // ADD SIDE BORDERS
    for (int i=pspDebugScreenGetY(); i<SCREEN_HEIGHT; i++) {
        pspDebugScreenSetXY(0, i);
        printf("*                                                                  *");
    }

    // BOTTOM BORDER
    pspDebugScreenSetXY(0, 33);
    printf("********************************************************************");
}

int main(SceSize args, void *argp) {

    pspDebugScreenInit();

    SceCtrlData pad;
    char *options[] = {
        "PRO Shell",
        "Custom Firmware Settings",
        "Plugins Manager",
        "Exit",
    };

    int size = (sizeof(options) / sizeof(options[0]))-1;
    int dir = 0;

    draw(options, size, dir);

    while(1) {

        sceDisplayWaitVblankStart();

        sceCtrlPeekBufferPositive(&pad, 1);
        
        // CONTROLS
        if (pad.Buttons & PSP_CTRL_DOWN) {
            sceKernelDelayThread(200000);
        	dir++;
        	if(dir>size) dir = 0;

            draw(options, size, dir);
        }
        if (pad.Buttons & PSP_CTRL_UP) {
            sceKernelDelayThread(200000);
        	dir--;
        	if(dir<0) dir = size;
            
            draw(options, size, dir);
        }
        if ((pad.Buttons & (PSP_CTRL_CROSS | PSP_CTRL_CIRCLE))) {
            sceKernelDelayThread(200000);
            int ret = selected_choice(dir);
            if(ret==0) break;
            
            draw(options, size, dir);
        }
    }

    sceKernelExitGame();
    return 0;
}

int module_start(int argc, void* argv){

    sctrlArkGetConfig(&ark_config);

    void pspmalloc_init(int use_vpl);
    pspmalloc_init(0);

    int uid = sceKernelCreateThread("ClassicRecovery", main, 16 - 1, 32*1024, PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU, NULL);
    sceKernelStartThread(uid, 0, NULL);
}
