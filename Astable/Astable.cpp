#include "Astable.h"

void IRAM_ATTR Astable::handler(void *self)  {
    Astable *that = (Astable *)self;
    that->numticks+=1;
};

void Astable::measure() {
    unsigned int now = pdTICKS_TO_MS(xTaskGetTickCount());
    unsigned int elapsed=now-lastMillis;
    unsigned int nt=numticks;
    Message msg;
    MeasureResult *result=(MeasureResult *)msg.payload;
    if(r1==0) {
        result->value = (elapsed*1442695.04088896/(c*nt))-2.0*r2;
    } else if(r2==0) {
        result->value = (elapsed*721347.520444482)/(c*nt)-0.5*r1-r2plus;
    } else {
        result->value = (elapsed*1442695.04088896)/(nt*(r1+2.0*r2));
    }
    result->channel=channelId;
    result->ticks=nt;
    result->elapsed=elapsed;
    msg.type=MessageType::AstableResult;
    systemQueue.send(&msg);
    numticks=0;
    lastMillis=pdTICKS_TO_MS(xTaskGetTickCount());
}

void Astable::help() {
    systemQueue.send(MessageType::Stdout,"0:start (ch) (start=1,stop=0) ");
    systemQueue.send(MessageType::Stdout,"1:pin= (ch) (pin) ");
    systemQueue.send(MessageType::Stdout," ch=-1 is en for start and pin");
    systemQueue.send(MessageType::Stdout,"2:r1= (ch) (r1) ");
    systemQueue.send(MessageType::Stdout,"3:r2plus= (ch) (r2plus) ");
    systemQueue.send(MessageType::Stdout,"4:r2= (ch) (r2) ");
    systemQueue.send(MessageType::Stdout,"5:c= (ch) (c) ");
    systemQueue.send(MessageType::Stdout,"6:config (ch) (any) ");
}

void Astable::command(Message * msg) {
    CommandPayload *payload = (CommandPayload *)msg->payload;
    int cmd = payload->arg1;
    int ch = payload->arg2;
    int value = payload->arg3;
    if(ch == -1) {
        switch(cmd) {
            case 0:
                if(value==1) {
                    enable();
                } else {
                    disable();
                }
                break;
            case 1:
                enablePin=(gpio_num_t)value;
                break;
            case 6:
                systemQueue.send(MessageType::Stdout,"Enable pin: %u",enablePin);
                break;
            default:
                help();
        }
        return;
    }
    if(ch>CONFIG_MSG_ASTABLE_CHANNEL_COUNT)
        systemQueue.send(MessageType::Stdout,"have only %u channels",CONFIG_MSG_ASTABLE_CHANNEL_COUNT);
    switch(cmd) {
        case 0:
            if(value==1)
                channel[ch].start();
            else
                channel[ch].stop();
            break;
        case 1:
            channel[ch].pin = (gpio_num_t)value;
            break;
        case 2:
            channel[ch].r1 = value;
            break;
        case 3:
            channel[ch].r2plus = value;
            break;
        case 4:
            channel[ch].r2 = value;
            break;
        case 5:
            channel[ch].c = value;
            break;
        case 6:
            systemQueue.send(MessageType::Stdout,"pin: %u",channel[ch].pin);
            systemQueue.send(MessageType::Stdout,"r1: %u, r2plus=%u",channel[ch].r1,channel[ch].r2plus);
            systemQueue.send(MessageType::Stdout,"r2: %u, c=%u",channel[ch].r2,channel[ch].c);
            break;
        default:
            help();
    }
}
Astable::Astable() {
    channelId = -1;
    numticks=0;
    lastMillis=0;
    pin=(gpio_num_t)-1;
    r1=0;
    r2plus=0;
    r2=0;
    c=0;

}
void Astable::begin() {
    for(int i=0;i<CONFIG_MSG_ASTABLE_CHANNEL_COUNT;i++) {
        channel[i].channelId=i;
    }
    esp_err_t err = gpio_install_isr_service(0);
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
        systemQueue.send(MessageType::Stdout,
        "Failed to install ISR service: %s\n",
            esp_err_to_name(err));
    }
    systemQueue.registerListener(MessageType::AstableCommand,command);
    systemQueue.registerListener(MessageType::OneHz,listener);
}
void Astable::enable() {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << enablePin),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);
    gpio_set_level(enablePin, 1);
}
void Astable::disable() {
    gpio_set_level(enablePin, 0);
}
void Astable::start() {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << pin),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
    };
    gpio_config(&io_conf);

    gpio_isr_handler_add(pin, handler, this);

    numticks=0;
    lastMillis=pdTICKS_TO_MS(xTaskGetTickCount());
}
void Astable::stop() {
    gpio_isr_handler_remove(pin);
    lastMillis=0;
}

void Astable::listener(Message *msg) {
    for(int i=0;i<CONFIG_MSG_ASTABLE_CHANNEL_COUNT;i++) {
        if(channel[i].lastMillis!=0)
            channel[i].measure();
    }
}


Astable Astable::channel[CONFIG_MSG_ASTABLE_CHANNEL_COUNT];
gpio_num_t Astable::enablePin=(gpio_num_t)-1;