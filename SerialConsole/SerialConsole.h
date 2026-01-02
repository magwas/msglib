#include "MessageQueue.h"

class SerialConsole {
    protected:
        static void console(Message *msg);
        static void task(void *self);
        static  QueueHandle_t uart_queue;
    public:
        void begin();
};

extern SerialConsole serialConsole;

