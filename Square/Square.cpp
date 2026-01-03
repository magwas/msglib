#include "Square.h"

gpio_num_t Square::port = GPIO_NUM_NC;
int Square::level = 0;
void Square::blip(Message *msg) {
    if(port != -1) {
        gpio_set_level(port, level);
        level = !level;
    }
}

void Square::command(Message *msg) {
    CommandPayload *payload = (CommandPayload *)msg->payload;

    gpio_config_t io_conf = {};
    io_conf.pin_bit_mask = (1ULL << (int)payload->arg1);
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.intr_type = GPIO_INTR_DISABLE;
    gpio_config(&io_conf);

    port = (gpio_num_t)payload->arg1;
}

void Square::begin() {
    systemQueue.registerListener(MessageType::OneHz, &blip);
    systemQueue.registerListener(MessageType::Square, &command);
}

Square tester = Square();