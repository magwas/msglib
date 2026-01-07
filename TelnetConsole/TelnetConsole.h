#include "MessageQueue.h"

class TelnetConsole {
    protected:
        static int client_fd;
        static void console(Message *msg);
        static void telnet_task(void *pvParameters);
    public:
        static void begin();
};