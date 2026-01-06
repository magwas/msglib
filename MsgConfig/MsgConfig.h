#include "MessageQueue.h"
#include "nvs_flash.h"
#include "nvs.h"

class MsgConfig {
    protected:
        static bool pristine;
        static nvs_handle_t handle;
        static Message cache[CONFIG_MSG_CONFIG_ENTRY_COUNT];
        static void store();
        static void retrieve();
        static void format();
        static void apply();
        static void add(Message *msg);
        static void del(Message *msg);
        static void list();
        static void command(Message *msg);
    public:
        static void begin();
};

extern MsgConfig msgConfig;