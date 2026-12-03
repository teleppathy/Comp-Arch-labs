ifneq ($(KERNELRELEASE),)
include Kbuild
else
KDIR ?= /home/viktoria/repos/linux-stable
PWD := $(shell pwd)

default:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
endif
