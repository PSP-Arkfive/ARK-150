#include <pspsdk.h>
#include <pspkernel.h>
#include <psputilsforkernel.h>

#include <ciso.h>
#include <systemctrl_se.h>

#include "umd9660_driver.h"

int read_raw_data(void* arg, void* addr, u32 size, u32 offset);

CisoFile g_ciso_file = {
    .read_data = &read_raw_data,
    .memalign = &oe_memalign,
    .free = &oe_free,
};

// ciso data
int read_raw_data(void* arg, void* addr, u32 size, u32 offset)
{
    return ReadUmdFileRetry(addr, size, offset);
}

int CisofileReadSectors(int lba, int nsectors, void *buf)
{
	return ciso_read(&g_ciso_file, buf, nsectors * ISO_SECTOR_SIZE, lba * ISO_SECTOR_SIZE)/ISO_SECTOR_SIZE;
}

// for libcisoread
int zlib_inflate(void* dst, int dst_len, void* src){
    return sceKernelDeflateDecompress(dst, dst_len, src, NULL);
}
