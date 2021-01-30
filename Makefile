TARGET = FlappyBird
OBJS = main.o birdctrlr.o pipectrlr.o loadimage.o keyctrlr.o backctrlr.o collision.h graphics.o framebuffer.o
INCDIR =
CFLAGS = -O3 -G0 -Wall -mgp32  -mlong32 -g
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)
LIBDIR =
LDFLAGS =
LIBS = -lpspgum -lpsppower -lpspgu -lpng -lz -lm -lstdc++
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = FlappyBird
PSP_EBOOT_ICON = NULL
PSP_EBOOT_ICON1 = NULL
PSP_EBOOT_UNKPNG = NULL

PSP_EBOOT_SFO = PARAM.SFO
PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak