K = FreeRTOS-Kernel
CPU = -mcpu=cortex-m3 -mthumb
INC = -I. -I$(K)/include -I$(K)/portable/GCC/ARM_CM3
CSRC = startup.c $(K)/tasks.c $(K)/queue.c $(K)/list.c $(K)/portable/GCC/ARM_CM3/port.c $(K)/portable/MemMang/heap_4.c

app.elf: main.cpp $(CSRC) FreeRTOSConfig.h link.ld
	rm -rf build && mkdir build
	for f in $(CSRC); do arm-none-eabi-gcc $(CPU) -O1 -Wall $(INC) -c $$f -o build/$$(basename $$f .c).o || exit 1; done
	arm-none-eabi-g++ $(CPU) -O1 -Wall -fno-exceptions -fno-rtti $(INC) -c main.cpp -o build/main.o
	arm-none-eabi-g++ $(CPU) -nostartfiles --specs=nano.specs --specs=nosys.specs -T link.ld build/*.o -o $@

test: app.elf
	python3 check.py
