#include "MessageQueue.h"

class TelnetConsole {
    protected:
        void callback(Message *msg);
    public:
        void begin();
};