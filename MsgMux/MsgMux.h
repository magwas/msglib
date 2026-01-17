#include "MessageQueue.h"
#include "driver/gpio.h"

class MsgMux {
    protected:
        static gpio_num_t pin_a0;
        static gpio_num_t pin_a1;
        static gpio_num_t pin_a2;
        static gpio_num_t pin_d;
        static gpio_num_t pin_en[CONFIG_MSG_MUX_CHIP_COUNT];
        static void command(Message *msg);
        static void set(int chip,int outputNumber);
        static void setD(int chip,int outputNumber,int d) ;
        static void clear(int chip,int outputNumber);
        static void configPin(int pin);
    public:
        static void begin();
};