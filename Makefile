CC =  arm-none-eabi-gcc

INCDIRS = -I./drivers/stm32f411_drivers/inc \
		  -I./drivers/common \
		  -I./libs/as5600 \
		  -I./src/conveyor-control \
		  -I./src/app

CFLAGS = -mcpu=cortex-m4 -g -O0 -c -Wall -Wextra -nostdlib $(INCDIRS)

LDFLAGS = -mcpu=cortex-m4 -g -O0 -T ./targets/stm32f411/linker.ld -Wall -Wextra -nostdlib $(INCDIRS) -lgcc

BUILDDIR = ./build/scara-robot-firmware/

OBJECTS = main.o startup.o $(libs_objects) $(peripherals_drivers_objects) conveyor-control.o

peripherals_drivers_directory = ./drivers/stm32f411_drivers/src/

peripherals_drivers_objects = gpio.o rcc.o usart.o i2c.o tim.o

libs_directory = ./libs/

libs_objects = as5600.o

target_directory = ./targets/stm32f411/

all: final
	@echo Todo salió bien!

files = $(wildcard $(BUILDDIR)*.o)

final: $(OBJECTS)
	@$(CC) $(files) $(LDFLAGS) -o $(BUILDDIR)final

main.o: ./src/app/main.c
	@$(CC) $(CFLAGS) $^ -o $(BUILDDIR)$@

startup.o: $(target_directory)startup.c
	@$(CC) $(CFLAGS) $^ -o $(BUILDDIR)$@

as5600.o: $(libs_directory)as5600/as5600.c
	@$(CC) $(CFLAGS) $^ -o $(BUILDDIR)$@

conveyor-control.o: ./src/conveyor-control/conveyor-control.c
	@$(CC) $(CFLAGS) $^ -o $(BUILDDIR)$@

gpio.o: $(peripherals_drivers_directory)gpio.c
	@$(CC) $(CFLAGS) $^ -o $(BUILDDIR)$@

rcc.o: $(peripherals_drivers_directory)rcc.c
	@$(CC) $(CFLAGS) $^ -o $(BUILDDIR)$@

usart.o: $(peripherals_drivers_directory)usart.c
	@$(CC) $(CFLAGS) $^ -o $(BUILDDIR)$@

i2c.o: $(peripherals_drivers_directory)i2c.c
	@$(CC) $(CFLAGS) $^ -o $(BUILDDIR)$@

tim.o:$(peripherals_drivers_directory)tim.c
	@$(CC) $(CFLAGS) $^ -o $(BUILDDIR)$@

.PHONY: clean
clean:
	rm -rf $(BUILDDIR)*.o $(BUILDDIR)final

.PHONY: start
start:
	openocd -f /usr/share/openocd/scripts/interface/stlink.cfg -f /usr/share/openocd/scripts/target/stm32f4x.cfg

.PHONY: load
load:
	arm-none-eabi-gdb $(BUILDDIR)final -ex 'target remote localhost:3333' -ex 'monitor reset halt' -ex 'load' 
