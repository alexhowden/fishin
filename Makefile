# the ARM compiler prefix is set only in the interactive build shell
ifndef CROSS_COMPILE
$(error CROSS_COMPILE is not set: run make inside the build shell)
endif

CC = $(CROSS_COMPILE)gcc

# Miyoo Mini Plus processor (ARM Cortex-A7): the same flags as Onion's own apps
ARCH = -marm -mtune=cortex-a7 -mfpu=neon-vfpv4 -mfloat-abi=hard -march=armv7ve

# flags/libs
CFLAGS = -std=gnu18 -Wall -Wextra -MMD -MP
LDFLAGS = -Wl,-rpath=/mnt/SDCARD/.tmp_update/lib
LDLIBS = -lSDL

# aliases
TARGET = fishin
SRC_DIR = src
BUILD_DIR = build
DIST_DIR = dist/Fishin

# file lists
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC))
DEP = $(OBJ:.o=.d)

.PHONY: all clean dist

# linking/compiling
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(ARCH) $(LDFLAGS) $(OBJ) -o $@ $(LDLIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(ARCH) $(CFLAGS) -c $< -o $@

-include $(DEP)

# device app folder: copy dist/Fishin to /mnt/SDCARD/App/Fishin on the device
dist: $(TARGET)
	rm -rf $(DIST_DIR)
	mkdir -p $(DIST_DIR)
	cp $(TARGET) app/config.json app/launch.sh $(DIST_DIR)/
	cp assets/app/icon.png $(DIST_DIR)/icon.png

clean:
	rm -rf $(BUILD_DIR) $(TARGET) dist
