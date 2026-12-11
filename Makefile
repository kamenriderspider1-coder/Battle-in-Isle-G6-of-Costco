# Native Nintendo Switch build using devkitPro/libnx and SDL2.
TARGET := NorthVegasRoam
BUILD := build
SOURCES := source
INCLUDES :=
ARCH := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft
CFLAGS := -g -Wall -Wextra -O2 -ffunction-sections -fdata-sections $(ARCH)
CFLAGS += $(INCLUDES) -D__SWITCH__ $(shell sdl2-config --cflags)
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions
LDFLAGS := -specs=$(DEVKITPRO)/libnx/switch.specs -Wl,-Map,$(notdir $*.map)
LIBS := $(shell sdl2-config --libs) -lnx -lm
LIBDIRS := $(PORTLIBS) $(DEVKITPRO)/libnx
include $(DEVKITPRO)/libnx/switch_rules
