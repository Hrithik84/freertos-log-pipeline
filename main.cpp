// Two FreeRTOS tasks on a Cortex-M3 (QEMU mps2-an385). All radio data is simulated.
#include <cstdint>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

namespace {

volatile uint32_t* const UART = reinterpret_cast<uint32_t*>(0x40004000);

void put(char c) { while (UART[1] & 1u) {} UART[0] = c; }
void print(const char* s) { while (*s) put(*s++); }
void print(int v) {
    if (v < 0) { put('-'); v = -v; }
    if (v >= 10) print(v / 10);
    put('0' + v % 10);
}

struct Sample { int seq; int rsrpDbm; };

// Type-safe wrapper around a FreeRTOS queue
template <typename T, int N>
class Queue {
public:
    void create() { h_ = xQueueCreate(N, sizeof(T)); configASSERT(h_); }
    void send(const T& v) { xQueueSend(h_, &v, portMAX_DELAY); }
    T receive() { T v; xQueueReceive(h_, &v, portMAX_DELAY); return v; }
private:
    QueueHandle_t h_ = nullptr;
};

Queue<Sample, 8> samples;
constexpr int kCount = 50;

void exitQemu() {  // semihosting SYS_EXIT
    register int op asm("r0") = 0x18;
    register int reason asm("r1") = 0x20026;
    asm volatile("bkpt 0xAB" : : "r"(op), "r"(reason));
}

void producer(void*) {
    for (int i = 0; i < kCount; ++i) {
        samples.send({i, -80 - (i * 7) % 45});  // -80 to -124 dBm
        vTaskDelay(pdMS_TO_TICKS(2));
    }
    vTaskDelete(nullptr);
}

void consumer(void*) {
    for (int i = 0; i < kCount; ++i) {
        const Sample s = samples.receive();
        print("SAMPLE,"); print(s.seq); print(","); print(s.rsrpDbm);
        print(s.rsrpDbm < -110 ? ",WEAK\n" : ",OK\n");
    }
    print("DONE\n");
    exitQemu();
    for (;;) {}
}

}  // namespace

int main() {
    UART[4] = 16;  // baud divider
    UART[2] = 1;   // enable TX
    samples.create();
    configASSERT(xTaskCreate(producer, "prod", 256, nullptr, 2, nullptr) == pdPASS);
    configASSERT(xTaskCreate(consumer, "cons", 256, nullptr, 3, nullptr) == pdPASS);
    vTaskStartScheduler();
    for (;;) {}
}
