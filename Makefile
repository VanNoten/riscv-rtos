CC      = riscv64-unknown-elf-gcc
QEMU    = qemu-system-riscv32

CFLAGS  = -g -ffreestanding -nostdlib -fno-builtin -Wall -Wextra \
          -march=rv32im_zicsr -mabi=ilp32 -I. -Ikernel -Idrivers
LDFLAGS = -T kernel/kernel.ld

BUILD   = build
SRCS_S  = $(wildcard kernel/*.S)
SRCS_C  = $(wildcard kernel/*.c) $(wildcard drivers/*.c)

OBJS    = $(patsubst kernel/%.S, $(BUILD)/%.o, $(SRCS_S)) \
          $(patsubst kernel/%.c, $(BUILD)/%.o, $(filter kernel/%, $(SRCS_C))) \
          $(patsubst drivers/%.c, $(BUILD)/%.o, $(filter drivers/%, $(SRCS_C)))
TARGET  = $(BUILD)/kernel.elf

all: $(TARGET)

$(TARGET): $(OBJS) kernel/kernel.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -lgcc -o $@

$(BUILD)/%.o: kernel/%.S | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: kernel/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: drivers/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

run: $(TARGET)
	$(QEMU) -machine virt -bios none -nographic -kernel $(TARGET)

debug: $(TARGET)
	$(QEMU) -machine virt -bios none -nographic -kernel $(TARGET) -s -S

clean:
	rm -rf $(BUILD)

.PHONY: all run debug clean
