# LTE-style log pipeline (learning project, simulated data)
FreeRTOS + C++ on an emulated ARM Cortex-M3, with a Python checker.

Setup (Ubuntu or WSL):

    sudo apt install gcc-arm-none-eabi libstdc++-arm-none-eabi-newlib libnewlib-arm-none-eabi qemu-system-arm make git python3
    git clone --depth 1 --branch V11.1.0 https://github.com/FreeRTOS/FreeRTOS-Kernel.git
    make test

## Make it your own
1. Add a third task that reports the average RSRP of every 10 samples.
2. Swap the task priorities and explain what changes, and why.
3. Make the queue length 1 and explain what happens.
4. Print each task's unused stack with uxTaskGetStackHighWaterMark.
5. Add a Python check for the averages.

## Be ready to explain
Preemption and priorities, blocking on a queue, vTaskDelay, stack vs heap,
heap_4, the startup file and vector table, and why the data is simulated.
