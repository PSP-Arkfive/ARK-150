TARGET = vshctrl150

OBJS = \
	main.o \
	imports.o \
	src/vshmenu.o \
	src/registry.o \
	src/dirent_track.o \
	src/disctype.o \
	src/isoreader.o \
	src/virtual_mp4.o \
	src/virtual_pbp.o \
	src/vshpatch.o \
	src/xmbiso.o \

INCDIR = include
CFLAGS = -std=c99 -Os -G0 -Wall -fno-pic $(addprefix -I, $(INCDIR))

CFLAGS += -I include -fshort-wchar

CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)

BUILD_PRX = 1
PRX_EXPORTS = exports.exp

USE_KERNEL_LIBC=1
USE_KERNEL_LIBS=1

LIBDIR = 
LDFLAGS =  -nostartfiles
LIBS = -lcisoread -lpspsystemctrl_kernel -lpspusbdevice_driver -lpspreg

PSP_FW_VERSION = 150

PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
