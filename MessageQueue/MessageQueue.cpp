#include <string.h>
#include "MessageQueue.h"
#include "freertos/portmacro.h"

void task(void *param) {
    MessageQueue* queue=(MessageQueue*)param;
    Message msg;
    while(1) {
        if(pdPASS == queue->receive(&msg)) {
            queue->dispatch(&msg);
        }
        vTaskDelay(2);
    }
}

void MessageQueue::begin() {
    mutex = xSemaphoreCreateMutex();
    queue = xQueueCreate(CONFIG_MSG_QUEUE_LENGTH,sizeof(Message));
    for(int i=0;i<CONFIG_MSG_LISTENERS_COUNT_MAX;i++) {
        listeners[i].type=MessageType::None;
    }
    BaseType_t created = xTaskCreate(
        task,
        "dispatcher",
        4000,
        (void *) this,
        1,NULL);
    if(created != pdPASS)
        printf("failed to create dispatcher task:%u\n",created);
}


void MessageQueue::send(Message *messageP) {
    int waitTicks = 0;
    if(pdFALSE==xPortInIsrContext())
        waitTicks=10;
    xQueueSend(queue, (void *)messageP, waitTicks);
}

void MessageQueue::send(MessageType type, char value) {
    Message msg;
    msg.type=type;
    msg.payload[0]=value;
    send(&msg);
}


void MessageQueue::send(MessageType type, const char* fmt,...) {
    Message msg;
    msg.type = type;
    va_list args;
    va_start(args, fmt);
    vsnprintf(msg.payload,CONFIG_MSG_PAYLOAD_LENGTH, fmt, args);
    va_end(args);
    send(&msg);
}

void MessageQueue::send(MessageType type, size_t length, ...) {
    va_list args;
    va_start(args, length);
    Message msg;
    msg.type=type;
    memcpy(msg.payload,args,length);
    send(&msg);
}


BaseType_t MessageQueue::receive(Message *msg) {
    return xQueueReceive(queue, (void *)msg, 10);
}

int MessageQueue::registerListener(MessageType type,Listener listener) {
    taskENTER_CRITICAL(mutex);
    for(int i=0;i<CONFIG_MSG_LISTENERS_COUNT_MAX;i++) {
        if(listeners[i].type==MessageType::None) {
            listeners[i].type = type;
            listeners[i].listener = listener;
            taskEXIT_CRITICAL(mutex);
            return i;
        }
    }
    taskEXIT_CRITICAL(mutex);
    return -1;
}

int MessageQueue::unregisterListener(MessageType type,Listener listener) {
    taskENTER_CRITICAL(mutex);
    for(int i=0;i<CONFIG_MSG_LISTENERS_COUNT_MAX;i++) {
        if(listeners[i].type==type && listeners[i].listener == listener) {
            listeners[i].type = MessageType::None;
            taskEXIT_CRITICAL(mutex);
            return i;
        }
    }
    taskEXIT_CRITICAL(mutex);
    return -1;
}
int MessageQueue::dispatch(Message *msg) {
    int count = 0;
    for(int i=0;i<CONFIG_MSG_LISTENERS_COUNT_MAX;i++) {
        if(listeners[i].type == MessageType::All || listeners[i].type==msg->type) {
            (*(listeners[i].listener))(msg);
            count++;
        }
    }
    return count;
}

MessageQueue systemQueue = MessageQueue();
