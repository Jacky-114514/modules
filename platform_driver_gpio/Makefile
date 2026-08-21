obj-m += platform_driver_gpio.o
KDIR := /home/jacky/rockchip/lubancat/LubanCat_Linux_Generic_SDK/kernel-6.1
PWD ?= $(shell pwd)

all:
	make -C $(KDIR) M=$(PWD) modules
clean:
	rm -f *.ko *.o *.mod.c *.symvers *.order *.mod .file* .modules* .Module* .*.cmd