obj-m += dev_t.o
KDIR := /home/jacky/rockchip/lubancat/LubanCat_Linux_Generic_SDK/kernel-6.1
PWD ?= $(shell pwd)

all:
	make -C $(KDIR) M=$(PWD) modules
clean:
	find . -type f \( \
    -name "*.ko" -o \
    -name "*.o" -o \
    -name "*.mod.c" -o \
    -name "*.symvers" -o \
    -name "*.order" -o \
    -name "*.mod" -o \
    -name ".file*" -o \
    -name ".modules*" -o \
    -name ".Module*" -o \
    -name ".*.cmd" \
\) -delete
