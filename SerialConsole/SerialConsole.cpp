#include "SerialConsole.h"
#include "freertos/task.h"
#include <cstring>

void SerialConsole::task(void *self) {
    Message msg;
    msg.type = MessageType::Stdin;


    while (true) {
        if (fgets(msg.payload, CONFIG_MSG_PAYLOAD_LENGTH, stdin) != NULL) {
            systemQueue.send(&msg);
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void SerialConsole::console(Message *msg) {
    printf("[console]%s\n",msg->payload);
}


void SerialConsole::begin() {
    BaseType_t created = xTaskCreate(
        task,
        "serialconsole",
        4000,
        (void *) this,
        1,NULL);
    if(created != pdPASS)
        printf("failed to create task:%u\n",created);
    systemQueue.registerListener(MessageType::Stdout,console);

}

SerialConsole serialConsole = SerialConsole();