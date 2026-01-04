#include "Command.h"
#include <cstring>

#ifndef COMMAND_TABLE
    #error "please define COMMAND_TABLE with some ENTRY(string,type,#args)"
#endif

#define ENTRY(str, type, args) const char cmd_##str##_str[] = #str;
COMMAND_TABLE
#undef ENTRY

const CommandEntry commandTable[] = {
#define ENTRY(str, type, args) {cmd_##str##_str, {MessageType::type, args}},
COMMAND_TABLE
#undef ENTRY
};

volatile int Command::didRead =0;

Message Command::userInput={MessageType::Command,""};

void Command::readLine(Message *msg) {
    char received = msg->payload[0];
    if(10 == received) {
        userInput.payload[didRead]=0;
        systemQueue.send(&userInput);
        didRead = 0;
        return;
    }
    userInput.payload[didRead]=received;
    didRead+=1;
    if(didRead>=CONFIG_MSG_PAYLOAD_LENGTH-1)
    didRead = 0;
}

#define TABLE_SIZE  (sizeof(commandTable) / sizeof(CommandEntry))

const CommandEntry* Command::commandForMessageType(MessageType type) {
    for (uint8_t i = 0; i < TABLE_SIZE; i++) {
        if(type == commandTable[i].params.type) {
            return &commandTable[i];
        }
    }
    return NULL;
}

CommandParams Command::commandToMessageType(const char* command) {
    for (uint8_t i = 0; i < TABLE_SIZE; i++) {
        const char* namePtr = commandTable[i].name;
        int iseq = strcmp(command, namePtr);
        if ( iseq == 0) {
            CommandParams params;
            params.type = commandTable[i].params.type;
            params.args = commandTable[i].params.args;
            return params;
        }
    }
    return CommandParams{MessageType::None, 0};
}

void Command::help() {
#define ENTRY(cmd,msg,args) systemQueue.send(MessageType::Stdout, #cmd ":" #args " args");
COMMAND_TABLE
#undef ENTRY
}

void Command::parseCommand(char *payload, Message* msg) {
    uint32_t arg1;
    uint32_t arg2;
    uint32_t arg3;
    char command[CONFIG_MSG_PAYLOAD_LENGTH];
    int tokens =sscanf(payload, "%s %lu %lu %lu\n",command, &arg1, &arg2, &arg3);
    CommandParams params = commandToMessageType(command);
    if(params.type == MessageType::None) {
        help();
        return;
    }
    if(params.args == 0xff) {
        msg->type = params.type;
        size_t read;
        sscanf(payload,"%s %n\n",command,&read);
        strncpy(msg->payload,payload+read,CONFIG_MSG_PAYLOAD_LENGTH-read);
        return;
    }
    if(tokens != params.args +1) {
        systemQueue.send(MessageType::Stdout,"need %u args: %.10s",params.args,payload);
        return;
    }
    msg->type = params.type;
    CommandPayload *newPayload = (CommandPayload *)msg->payload;
    newPayload->arg1 = arg1;
    newPayload->arg2 = arg2;
    newPayload->arg3 = arg3;
}

void Command::cmdParser(Message * message) {
    Message msg;
    char * payload=message->payload;
    msg.type=MessageType::None;
    parseCommand(payload,&msg);
    if(msg.type != MessageType::None)
        systemQueue.send(&msg);
}

void Command::messageToString(Message *msg,char *buffer) {
    char name[10];
    CommandEntry def;
    def.name=name;
    if(msg->type == MessageType::AstableResult) {
        MeasureResult *result = (MeasureResult*)msg->payload;
        snprintf(buffer,CONFIG_MSG_PAYLOAD_LENGTH,"%f,%u,%u,%u\n",result->value,result->channel,result->ticks,result->elapsed);
        return;
    }
    const CommandEntry *entry = cmd.commandForMessageType(msg->type);
    if(NULL==entry) {
        entry=&def;
        snprintf(name,10,"?(%u)",(int)msg->type);
    }
    if(entry->params.args == 0xff) {
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wformat-truncation"
        snprintf(buffer,CONFIG_MSG_PAYLOAD_LENGTH,"%s %s",entry->name,(char *)msg->payload);
        #pragma GCC diagnostic pop
    } else {
        snprintf(buffer,CONFIG_MSG_PAYLOAD_LENGTH,"%s %u %u %u",entry->name,
            *((int*)(msg->payload)),
            *((int*)(msg->payload+4)),
            *((int*)(msg->payload+8)));
    }
}

void Command::begin(){
	systemQueue.send(MessageType::Stdout,"Command initialized");
    systemQueue.registerListener(MessageType::Stdin,&readLine);
    systemQueue.registerListener(MessageType::Command,&cmdParser);
}
