ifneq ($(KERNELRELEASE),)
obj-m := hello1.o hello2.o
ccflags-y += -I$(PWD)/inc -g -DDEBUG
else
KDIR ?= /home/mnt/repos/linux
ARCH ?= arm
CROSS_COMPILE ?= arm-linux-gnueabihf-

default:
	$(MAKE) -C $(KDIR) M=$$PWD ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules

clean:
	$(MAKE) -C $(KDIR) M=$$PWD ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) clean
endif
