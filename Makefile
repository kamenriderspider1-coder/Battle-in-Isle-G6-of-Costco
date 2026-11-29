# devkitPro Switch homebrew build
TARGET := NorthVegasRoam
BUILD := build
SOURCES := source
INCLUDES := 
ARCH := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft
CFLAGS := -g -Wall -O2 -ffunction-sections -fdata-sections $(ARCH)
CFLAGS += $(INCLUDES) -D__SWITCH__
LDFLAGS := -specs=$(DEVKITPRO)/libnx/switch.specs -Wl,-Map,$(notdir $*.map)
LIBS := -lnx
LIBDIRS := $(DEVKITPRO)/libnx
include $(DEVKITPRO)/libnx/switch_rules
