#include "MessageQueue.h"
#include "driver/gpio.h"

class Square {
    protected:
        static int level;
        static gpio_num_t port;
        static unsigned char value;
        static void blip(Message *msg);
    public:
        static void command(Message *msg);
        void begin();
};

extern Square tester;

