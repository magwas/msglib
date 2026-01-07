#include "MsgOneWireTemperature.h"
#include <onewire.h>
#include <cstring>


void MsgOneWireTemperature::command(Message *msg) {
    int command = * (int*) msg->payload;
    int value = * (int*) (msg->payload+sizeof(int));
    if(pin==-1 && command != 2) {
        systemQueue.send(MessageType::Stdout,"set up pin first");
        return;
    }

    onewire_addr_t address;
    switch(command) {
        case 1:
            switch(value) {
                case 1:
                    reset();
                    break;
                case 2:
                    search();
                    break;
                default:
                    break;
            };
            break;
        case 2:
            setpin(value);
            break;
        case 3:
            memcpy(&address,msg->payload+4,8);
            measure(address);
            break;
        default:
            break;
    }
}

void MsgOneWireTemperature::setpin(int pin) {
    MsgOneWireTemperature::pin = (gpio_num_t)pin;
}


void MsgOneWireTemperature::measure(onewire_addr_t address) {
    if(!reset())
        return;
    onewire_select(pin,address);
    onewire_write(pin, MEASURE_CMD);
    vTaskDelay(pdMS_TO_TICKS(750));

    if(!reset())
        return;
    
    onewire_select(pin,address);
    onewire_write(pin, READ_CMD);
    
    char scratchpad[9];
    for (uint8_t i = 0; i < 9; i++) {
        int read = onewire_read(pin);
        if(read<0) {
            systemQueue.send(MessageType::Stdout,"fail r scratch@%u:%d",i,read);
            return;
        }
        scratchpad[i] = (char) read;
    }
    
    if(!reset())
        return;

    uint8_t lsb= scratchpad[0];
    uint8_t msb= scratchpad[1]&7;
    bool sign = scratchpad[1]>>7;
    
    int16_t temp= lsb+256*msb;
    if(sign)
        temp=-temp;
    float tempC=(float)(.0625*temp);
    Message msg;
    msg.type=MessageType::Temperature;
    *(float*)msg.payload=tempC;
    *(int*)(msg.payload+4)=(int)(address&0xffffffff);
    *(int*)(msg.payload+8)=(int)(address>>32);
    
    systemQueue.send(&msg);

}


bool MsgOneWireTemperature::reset() {
    if(!onewire_reset(pin)) {
        systemQueue.send(MessageType::Stdout,"no device on onewire");
        return false;
    }
    return true;
}

void MsgOneWireTemperature::search() {
    systemQueue.send(MessageType::Stdout,"search");

    onewire_search_t searchState;
    onewire_search_start(&searchState);
    bool foundall=false;
    while(!foundall) {
        onewire_addr_t address = onewire_search_next(&searchState, pin);
        if(address ==  ONEWIRE_NONE)
            foundall=true;
        else {
            systemQueue.send(MessageType::ThermometerFound,8,(int)(address&0xffffffff),(int)(address>>32));
        }
    }

}

void MsgOneWireTemperature::begin() {
    systemQueue.registerListener(MessageType::thermometer,command);

}

gpio_num_t MsgOneWireTemperature::pin=(gpio_num_t)-1;
