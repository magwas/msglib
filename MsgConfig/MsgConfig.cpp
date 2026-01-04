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
    systemQueue.registerListener(MessageType::Config, command);
    systemQueue.registerListener(MessageType::ConfigAdd, add);
}

void MsgConfig::list() {
    char name[10];
    CommandEntry def;
    def.name=name;
    for(int i=0; i< CONFIG_MSG_CONFIG_ENTRY_COUNT;i++) {
        const CommandEntry *entry = cmd.commandForMessageType(cache[i].type);
        if(NULL==entry) {
            entry=&def;
            snprintf(name,10,"?(%u)",(int)cache[i].type);
        }
        if(entry->params.args == 0xff)
            systemQueue.send(MessageType::Stdout,"%s %s",entry->name,cache[i].payload);
        else
            systemQueue.send(MessageType::Stdout,"%s %u %u %u",entry->name,
                *((int*)(cache[i].payload)),
                *((int*)(cache[i].payload+4)),
                *((int*)(cache[i].payload+8)));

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


void MsgConfig::help() {
        systemQueue.send(MessageType::Stdout,"1: store");
        systemQueue.send(MessageType::Stdout,"2: retrieve");
        systemQueue.send(MessageType::Stdout,"3: format");
        systemQueue.send(MessageType::Stdout,"4: list");
        systemQueue.send(MessageType::Stdout,"5: apply");
        systemQueue.send(MessageType::Stdout,"-n: remove nth entry [0-%u]",CONFIG_MSG_CONFIG_ENTRY_COUNT-1);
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
            if(cmd<0) {
                int index = -cmd - 1;
                if(index < CONFIG_MSG_CONFIG_ENTRY_COUNT) {
                    cache[index].type=MessageType::None;
                    return;
                }
            }
            help();
    }
}
