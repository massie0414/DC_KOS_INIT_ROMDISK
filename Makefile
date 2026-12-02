#
# KOS_INIT_ROMDISK サンプル用 Makefile
#
# 注意: KOS 標準の KOS_ROMDISK_DIR ルールは romdiskbase を一緒にリンクし、
# __kos_romdisk を定義してしまうため、KOS_INIT_ROMDISK と同時には使えません。
# ここでは genromfs + bin2c で romdisk.o を自前で作ります。
#

TARGET  = romdisk_sample.elf
OBJS    = main.o romdisk.o
RD_DIR  = romdisk

all: rm-elf $(TARGET)

include $(KOS_BASE)/Makefile.rules

# romdisk/ 以下のファイル → romdisk.img
romdisk.img: $(shell find $(RD_DIR) -type f)
	$(KOS_GENROMFS) -f $@ -d $(RD_DIR) -v -x .gitignore

# romdisk.img → romdisk.o (シンボル名: romdisk_data / romdisk_size)
romdisk.o: romdisk.img
	$(KOS_BASE)/utils/bin2c/bin2c romdisk.img romdisk_tmp.c romdisk
	kos-cc -o $@ -c romdisk_tmp.c
	rm -f romdisk_tmp.c

$(TARGET): $(OBJS)
	kos-cc -o $(TARGET) $(OBJS)

clean: rm-elf
	-rm -f $(OBJS) romdisk.img romdisk_tmp.c

rm-elf:
	-rm -f $(TARGET)

run: $(TARGET)
	$(KOS_LOADER) $(TARGET)

dist: $(TARGET)
	$(KOS_STRIP) $(TARGET)
