
PSPSDK=$(shell psp-config --pspsdk-path)

TARGET = recovery150

OBJS =  main.o src/proshell.o src/submenu.o src/config.o src/list.o src/settings.o src/plugins.o

CFLAGS = -std=c99 -Os -G0 -Wall
INCDIR = include
LIBDIR = 

LIBS = -lansic -lpspmalloc -lpspuser -lpspsystemctrl_user -lpspvshctrl -lpspkubridge -larkctrl -lpspusb -lpspusbdevice_driver

CXXFLAGS = $(CFLAGS)
ASFLAGS = $(CFLAGS)
LDFLAGS = -nostartfiles
BUILD_PRX = 1

USE_PSPSDK_LIBS = 1
USE_PSPSDK_LIBC = 1

include $(PSPSDK)/lib/build.mak
