#include "MessageQueue.h"
#include <stdatomic.h>
#include "driver/gpio.h"

#define LN2 0.6931471805599453


struct MeasureResult {
    alignas(double) double value;
    int channel;
    alignas(int) int ticks;
    alignas(int) int elapsed;
};

class Astable {
    protected:
        static gpio_num_t enablePin;
        static Astable channel[ASTABLE_CHANNEL_COUNT];
        volatile int numticks;
        int channelId;
        gpio_num_t pin;
        int r1;
        int r2plus;
        int r2;
        int c;
        unsigned int lastMillis;
        static void IRAM_ATTR handler(void *self);
        static void listener(Message *msg);
        void measure();
        static void command(Message * msg);
        static void help();
    public:
        Astable();
        static void begin();
        static void enable();
        static void disable();
        void start();
        void stop();
};
