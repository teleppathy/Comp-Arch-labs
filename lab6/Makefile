ifneq ($(KERNELRELEASE),)
obj-m := hello.o
ccflags-y += -g
else
KDIR ?= /home/viktoria/repos/linux-stable
PWD := $(shell pwd)

default:
	$(MAKE) -C $(KDIR) M=$(PWD)
	cp hello.ko hello.ko.unstripped
	$(CROSS_COMPILE)strip -g hello.ko

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	rm -f hello.ko.unstripped

%.s %.i: %.c
	$(MAKE) -C $(KDIR) M=$(PWD) $@
endif
