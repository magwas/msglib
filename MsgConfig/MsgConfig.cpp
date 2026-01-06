#include "MsgConfig.h"
#include "nvs_flash.h"
#include "Command.h"
#include <cstring>

bool  MsgConfig::pristine;
nvs_handle_t  MsgConfig::handle;
Message  MsgConfig::cache[CONFIG_MSG_CONFIG_ENTRY_COUNT];

const char * NAMESPACE = "configuration";

void MsgConfig::format() {
    pristine=true;
    esp_err_t ret = nvs_flash_erase();
    if(ESP_OK != ret)
        systemQueue.send(MessageType::Stdout,"cannot format");
}

void MsgConfig::retrieve() {
        size_t configSize = sizeof(Message)*CONFIG_MSG_CONFIG_ENTRY_COUNT;
        esp_err_t ret = nvs_get_blob(handle, NAMESPACE, &cache, &configSize);
        if(ESP_OK != ret) {
            systemQueue.send(MessageType::Stdout,"error reading config");
            return;
        }
}

void MsgConfig::store() {
    size_t configSize = sizeof(Message)*CONFIG_MSG_CONFIG_ENTRY_COUNT;
    esp_err_t err = nvs_set_blob(handle, NAMESPACE, &cache, configSize);
    if (err != ESP_OK) {
            systemQueue.send(MessageType::Stdout,"error storing config");
            return;
    }
    err = nvs_commit(handle);
    if (err != ESP_OK) {
        systemQueue.send(MessageType::Stdout,"error committing config");
    }
}

void MsgConfig::begin() {
    for(int i=0;i<CONFIG_MSG_CONFIG_ENTRY_COUNT;i++) {
        cache[i].type=MessageType::None;
    }
    pristine = false;
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        format();
        return;
    }
    ret = nvs_open("configuration", NVS_READWRITE, &handle);
    if(ESP_OK != ret) {
        systemQueue.send(MessageType::Stdout,"error opening configuration");
        return;
    }
    retrieve();
    systemQueue.registerListener(MessageType::config, command);
    systemQueue.registerListener(MessageType::configadd, add);
    systemQueue.registerListener(MessageType::configdel, del);
}

void MsgConfig::list() {
    Message msg;
    msg.type=MessageType::Stdout;
    for(int i=0; i< CONFIG_MSG_CONFIG_ENTRY_COUNT;i++) {
        cmd.messageToString(&cache[i],msg.payload);
        systemQueue.send(&msg);
    }
}

void MsgConfig::add(Message *msg) {
    Message parsed;
    bzero((void *)&parsed, sizeof(parsed));
    cmd.parseCommand((char *)msg->payload, &parsed);
    for(int i=0; i< CONFIG_MSG_CONFIG_ENTRY_COUNT;i++) {
        if(cache[i].type==MessageType::None) {
            memcpy(&(cache[i]),&parsed,sizeof(parsed));
            return;
        }
    }
}

void MsgConfig::apply() {
    for(int i=0; i< CONFIG_MSG_CONFIG_ENTRY_COUNT;i++) {
        if(cache[i].type!=MessageType::None) {
            systemQueue.send(&cache[i]);
            vTaskDelay(pdMS_TO_TICKS(1));
        }
    }
}

void MsgConfig::del(Message *msg) {
    int index= *(int*)msg->payload;
    if(index < CONFIG_MSG_CONFIG_ENTRY_COUNT) {
        cache[index].type=MessageType::None;
        return;
    }
}

void MsgConfig::command(Message *msg) {
    CommandPayload *payload = (CommandPayload *)msg->payload;
    int cmd = payload->arg1;
    switch(cmd) {
        case 1:
            store();
            break;
        case 2:
            retrieve();
            break;
        case 3:
            format();
            break;
        case 4:
            list();
            break;
        case 5:
            apply();
            break;
        default:
            break;
    }
}
