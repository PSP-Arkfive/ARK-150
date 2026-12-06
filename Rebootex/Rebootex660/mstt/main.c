#include <string.h>

#include <cfwmacros.h>
#include <systemctrl.h>
#include <systemctrl_ark.h>
#include <bootloadex.h>
#include <bootloadex_ark.h>
#include <fat.h>
#include <syscon.h>

static BootLoadExConfig bleconfig = {
    .boot_type = TYPE_REBOOTEX,
    .boot_storage = MS_BOOT,
    .extra_io.psp_io = {
        .use_fatms371 = 0,
        .tm_path = "/TM/660TTARK",
        .FatMount = &MsFatMount,
        .FatOpen = &MsFatOpen,
        .FatRead = &MsFatRead,
        .FatClose = &MsFatClose,
    },
    .UnpackBootConfig = &UnpackBootConfigArkPSP,
    .seed_key = seed_key_660tt,
};

int cfwBoot(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7)
{
    REG32(0xbc10007c) |= 0xc8;
    __asm("sync"::);
    syscon_init();
    syscon_ctrl_ms_power(1);
    configureBoot(&bleconfig);
    findBootFunctions();
    patchBootPSP();
    return sceBoot(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
