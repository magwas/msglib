#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "config.h"



typedef struct  Message {
    MessageType type;
    char payload[CONFIG_MSG_PAYLOAD_LENGTH];
} Message;

struct CommandPayload {
    uint32_t arg1;
    uint32_t arg2;
    uint32_t arg3;
};
struct TemperaturePayload {
    float temp;
    uint32_t index;
};

struct MeasureResult {
    float value;
    int channel;
    int ticks;
    int elapsed;
};

typedef void (*Listener)(Message*);

typedef struct  ListenerEntry {
    MessageType type;
    Listener listener;
} ListenerEntry;



class MessageQueue {
    protected:
        SemaphoreHandle_t mutex = NULL;
        QueueHandle_t queue;
        ListenerEntry listeners[CONFIG_MSG_LISTENERS_COUNT_MAX];
    public:
        void begin();
        void send(Message *message);
        void send(MessageType type, char value);
        void send(MessageType type, const char* fmt, ...);
        void send(MessageType type, size_t length, ...);
        BaseType_t receive(Message* );
        int registerListener(MessageType type,Listener listener);
        int unregisterListener(MessageType type,Listener listener);
        int dispatch(Message *msg);
        MessageType registerMessageType(char const * name);
};

extern MessageQueue systemQueue;

#endif
