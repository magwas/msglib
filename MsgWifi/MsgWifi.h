#include "MessageQueue.h"
#include "esp_event.h"
#include "esp_wifi.h"

#define WIFI_SSID_LENGTH 32
#define WIFI_PASSWD_LENGTH 64

enum class WifiStatus : uint8_t {
    Disconnected,
    Started,
    Connected,
    GotIP
};
class MsgWifi {
    protected:
        static wifi_config_t wifi_config;
        static esp_netif_t *netif;
        static WifiStatus status;
        static void init();
        static void connect();
        static void disconnect();
        static void getStatus();
        static void command(Message *);
        static void help();
        static void eventHandler(void* arg, esp_event_base_t event_base,
                   int32_t event_id, void* event_data);
    public:
        static void begin();
};