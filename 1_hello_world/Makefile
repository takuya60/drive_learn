obj-m += helloworld.o
KDIR:=/home/alientek/ATOMPI--CA1/ATOMPI-CA1_SDK_v1.2/kernel
PWD?=$(shell pwd)
all:
		make -C $(KDIR) M=$(PWD) modules
clean:
		rm -f *.ko *.o *.mod.o *.mod.c *.symvers *.order_