#include <string.h>
#include "MessageQueue.h"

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
    printf("initializing queue\n");
    mutex = xSemaphoreCreateMutex();
    queue = xQueueCreate(CONFIG_MSG_QUEUE_LENGTH,sizeof(Message));
    for(int i=0;i<CONFIG_MSG_LISTENERS_COUNT_MAX;i++) {
        listeners[i].type=MESSAGE_TYPE_NONE;
    }
    for(int i=0;i<CONFIG_MSG_TYPES_MAX;i++) {
        messageNames[i]=NULL;
    }
    registerMessageType("None");
    registerMessageType("All");
    registerMessageType("Stdout");
    registerMessageType("Queuecmd");
    BaseType_t a = xTaskCreate(
        task,
        "queue",
        2000,
        (void *) this,
        1,NULL);
    printf("created task %u (%u)\n",a,pdPASS);
}


void MessageQueue::send(Message *messageP) {
    xQueueSend(queue, (void *)messageP, 10);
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
    Message msg;
    char *p=(char *) &length;
    p+= sizeof(size_t);
    msg.type=type;
    memcpy(msg.payload,p,length);
    send(&msg);
}


BaseType_t MessageQueue::receive(Message *msg) {
    return xQueueReceive(queue, (void *)msg, 10);
}

int MessageQueue::registerListener(MessageType type,Listener listener) {
    taskENTER_CRITICAL(mutex);
    for(int i=0;i<CONFIG_MSG_LISTENERS_COUNT_MAX;i++) {
        if(listeners[i].type==MESSAGE_TYPE_NONE) {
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
            listeners[i].type = MESSAGE_TYPE_NONE;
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
        if(listeners[i].type == MESSAGE_TYPE_ALL || listeners[i].type==msg->type) {
            (*(listeners[i].listener))(msg);
            count++;
        }
    }
    return count;
}

MessageType MessageQueue::registerMessageType(char const * name) {
    for(int i=0;i<CONFIG_MSG_TYPES_MAX;i++) {
        if(messageNames[i]==NULL) {
            messageNames[i]=(char *)name;
            return i;
        }
    }
    return -1;
}

MessageType MessageQueue::getMessageTypeByName(char * name){
    for(int i=0;i<CONFIG_MSG_TYPES_MAX;i++) {
        if(strcmp(messageNames[i],name)) {
            return i;
        }
    }
    return -1;
}

void MessageQueue::enumerateMessageTypes(MessageType console){
    for(int i=0;i<CONFIG_MSG_TYPES_MAX;i++) {
        if(messageNames[i] == NULL)
            return;
        send(console,"%u:%s",i,messageNames[i]);
    }
    return;
}

MessageQueue systemQueue = MessageQueue();
