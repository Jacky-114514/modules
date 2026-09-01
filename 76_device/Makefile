obj-m += my_device.o

KBUILD_EXTRA_SYMBOLS := /home/jacky/rockchip/lubancat/modules/75_bus02/Module.symvers

KDIR := /home/jacky/rockchip/lubancat/LubanCat_Linux_Generic_SDK/kernel-6.1
PWD ?= $(shell pwd)

all:
	make -C $(KDIR) M=$(PWD) modules

clean:
	rm -f *.ko *.o *.mod.c *.symvers *.order *.mod .file* .modules* .Module* .*.cmd