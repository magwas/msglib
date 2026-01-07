#include <MessageQueue.h>
#include "driver/gpio.h"
#include <onewire.h>

#define MEASURE_CMD      0x44
#define READ_CMD      0xBE

class MsgOneWireTemperature {
    protected:
        static gpio_num_t pin;
        static bool reset();
        static void search();
        static void setpin( int pin);
        static void measure(onewire_addr_t address);
        static void command(Message *msg);
    public:
        static void begin();
};

