#include "MsgWifi.h"
#include <cstring>
#include "esp_netif.h"

static int s_retry_num;

#define MAX_RETRY 5
void MsgWifi::eventHandler(void* arg, esp_event_base_t event_base,
    int32_t event_id, void* event_data) {
    if (event_base == WIFI_EVENT) {
        switch (event_id) {
            case WIFI_EVENT_STA_START:
                esp_wifi_connect();
                status=WifiStatus::Started;
                systemQueue.send(MessageType::Stdout,"wifi started");
                break;

            case WIFI_EVENT_STA_CONNECTED:
                status=WifiStatus::Connected;
                systemQueue.send(MessageType::Stdout,"wifi connected");
                break;

            case WIFI_EVENT_STA_DISCONNECTED:
                status=WifiStatus::Disconnected;
                systemQueue.send(MessageType::Stdout,"wifi disconnected");
                break;
        }
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        status=WifiStatus::GotIP;
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        systemQueue.send(MessageType::Stdout,"Got IP: " IPSTR, IP2STR(&event->ip_info.ip));
        s_retry_num = 0;
    }
}

void MsgWifi::init() {
    esp_netif_init();
    esp_event_loop_create_default();

    netif = esp_netif_create_default_wifi_sta();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    // Register event handlers
    esp_event_handler_instance_t instance_any_id;
    esp_event_handler_instance_t instance_got_ip;

    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT,
                                                        ESP_EVENT_ANY_ID,
                                                        &eventHandler,
                                                        NULL,
                                                        &instance_any_id));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT,
                                                        IP_EVENT_STA_GOT_IP,
                                                        &eventHandler,
                                                        NULL,
                                                        &instance_got_ip));

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));

}
void MsgWifi::connect() {
    init();
    ESP_ERROR_CHECK(esp_wifi_start());
}

void MsgWifi::disconnect() {
    esp_wifi_stop();
    esp_wifi_deinit();
    esp_netif_deinit();
    esp_netif_destroy_default_wifi(netif);
    netif=NULL;
    esp_event_loop_delete_default();
}
void MsgWifi::getStatus() {
    systemQueue.send(MessageType::Stdout,"status: %u",(int)status);

    if (netif != NULL) {
            esp_netif_ip_info_t ip_info;
            if (esp_netif_get_ip_info(netif, &ip_info) == ESP_OK) {
                systemQueue.send(MessageType::Stdout,"IP Address: " IPSTR, IP2STR(&ip_info.ip));
                systemQueue.send(MessageType::Stdout,"Netmask: " IPSTR, IP2STR(&ip_info.netmask));
                systemQueue.send(MessageType::Stdout,"Gateway: " IPSTR, IP2STR(&ip_info.gw));
            }
        }
}

void MsgWifi::help() {
    systemQueue.send(MessageType::Stdout,"1: connect");
    systemQueue.send(MessageType::Stdout,"2: disconnect");
    systemQueue.send(MessageType::Stdout,"3: report status");
}

void MsgWifi::command(Message *msg) {
    int cmd;
    switch(msg->type) {
        case MessageType::WifiSSID:
            strncpy((char *)wifi_config.sta.ssid,msg->payload,WIFI_SSID_LENGTH);
            break;
        case MessageType::WifiPasswd:
            strncpy((char *)wifi_config.sta.password,msg->payload,WIFI_PASSWD_LENGTH);
            break;
        case MessageType::Wifi:
            cmd = *((int*)msg->payload);
            switch(cmd) {
                case 1:
                    connect();
                    break;
                case 2:
                    disconnect();
                    break;
                case 3:
                    getStatus();
                    break;
                default:
                    help();
            }
        default:
            break;
    }

}

void MsgWifi::begin() {
    status=WifiStatus::Disconnected;
    wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;
    wifi_config.sta.pmf_cfg.capable = true;
    wifi_config.sta.pmf_cfg.required = false;
    systemQueue.registerListener(MessageType::WifiSSID,command);
    systemQueue.registerListener(MessageType::WifiPasswd,command);
    systemQueue.registerListener(MessageType::Wifi,command);
}

wifi_config_t MsgWifi::wifi_config = {};
WifiStatus MsgWifi::status = WifiStatus::Disconnected;
esp_netif_t *MsgWifi::netif=NULL;
