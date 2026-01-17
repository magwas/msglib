
#include "MsgMux.h"
void MsgMux::set(int chip,int outputNumber) {
    setD(chip,outputNumber,1);
}

void MsgMux::setD(int chip,int outputNumber,int d) {
    int a0=outputNumber&1;
    int a1=(outputNumber>>1)&1;
    int a2=(outputNumber>>2)&1;
    systemQueue.send(MessageType::Stdout,"a0=%u,a1=%u,a2=%u",a0,a1,a2);
    gpio_set_level(pin_a0, a0);
    gpio_set_level(pin_a1, a1);
    gpio_set_level(pin_a2, a2);
    gpio_set_level(pin_d, d);
    gpio_set_level(pin_en[chip],1);
    vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(pin_en[chip],0);
    gpio_set_level(pin_d, 0);
    systemQueue.send(MessageType::Stdout,"done");
}

void MsgMux::clear(int chip,int outputNumber) {
    setD(chip,outputNumber,0);
}

void MsgMux::configPin(int pin) {
    gpio_config_t io_conf = {};
    io_conf.pin_bit_mask = (1ULL << pin);
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.intr_type = GPIO_INTR_DISABLE;
    gpio_config(&io_conf);

}

void MsgMux::command(Message *msg) {
    int cmd=*(int*)msg->payload;
    int value = *(int*)(msg->payload+sizeof(int));
    systemQueue.send(MessageType::Stdout,"mux %u,%u",cmd,value);
    switch(cmd) {
        case 0:
            systemQueue.send(MessageType::Stdout,"a0=%u a1=%u a2=%u, s=%u",(int) pin_a0,(int) pin_a1,(int) pin_a2,(int)pin_d);
            break;
        case 1:
            pin_a0=(gpio_num_t)value;
            configPin(value);
            break;
        case 2:
            pin_a1=(gpio_num_t)value;
            configPin(value);
            break;
        case 3:
            pin_a2=(gpio_num_t)value;
            configPin(value);
            break;
        case 4:
            pin_d=(gpio_num_t)value;
            configPin(value);
            break;
        default:
            systemQueue.send(MessageType::Stdout,"default");
            if((cmd>=10)&&(cmd<(10+CONFIG_MSG_MUX_CHIP_COUNT))) {
            systemQueue.send(MessageType::Stdout,"en");
                configPin(value);
                pin_en[cmd-10]= (gpio_num_t)value;
            } else if((cmd>=30)&&(cmd<(30+CONFIG_MSG_MUX_CHIP_COUNT))) {
            systemQueue.send(MessageType::Stdout,"set");
                set(cmd-30,value);
            } else if((cmd>=50)&&(cmd<(50+CONFIG_MSG_MUX_CHIP_COUNT))) {
            systemQueue.send(MessageType::Stdout,"clear");
                clear(cmd-50,value);
            }
    }

}

void MsgMux::begin() {
    systemQueue.registerListener(MessageType::mux,command);
}

gpio_num_t MsgMux::pin_a0;
gpio_num_t MsgMux::pin_a1;
gpio_num_t MsgMux::pin_a2;
gpio_num_t MsgMux::pin_d;
gpio_num_t MsgMux::pin_en[CONFIG_MSG_MUX_CHIP_COUNT];
