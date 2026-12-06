TARGET = systemctrl150

OBJS = \
	main.o \
	src/cpuclock.o \
	src/flushcache.o \
	src/hooknids.o \
	src/loadexec.o \
	src/init.o \
	src/modulemanager.o \
	src/rebootex.o \
	src/sctrl.o \
	src/sctrl_se.o \
	src/sctrl_hen.o \
	src/oe_malloc.o \
	src/kubridge.o \
	src/syspatch.o \
	src/plugin.o \
	src/patches.o \
	src/controller.o \
	src/threadman.o \
	src/missingfunc.o \
	src/msstor_cache.o \
	src/iso/isofs_driver.o \
	src/iso/csoread.o \
	src/iso/isoread.o \
	src/iso/daxread.o \
	src/iso/umd9660_driver.o \
	src/iso/umd_patch.o \
	src/iso/umd9660_m33driver.o

all: $(TARGET).prx
INCDIR = include
CFLAGS = -std=c99 -Os -G0 -Wall -fno-pic $(addprefix -I, $(INCDIR))

CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)

BUILD_PRX = 1
PRX_EXPORTS = exports.exp

USE_KERNEL_LIBC=1
USE_KERNEL_LIBS=1

LIBDIR = lib
LDFLAGS =  -nostartfiles
LIBS = -lpspsemaphore -lpspdisplay_driver_weak -lpspreg_driver_weak

PSP_FW_VERSION = 150

PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
