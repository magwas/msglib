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
void Command::cmdParser(Message * message) {
    char * payload=message->payload;
    uint32_t arg1;
    uint32_t arg2;
    uint32_t arg3;
    char command[CONFIG_MSG_PAYLOAD_LENGTH];
    int tokens =sscanf(payload, "%s %lu %lu %lu\n",command, &arg1, &arg2, &arg3);
    CommandParams params = commandToMessageType(command);
    Message msg;
    msg.type=MessageType::Stdout;
    if(params.type == MessageType::None) {
        help();
        return;
    } else if(params.args == 0xff) {
        msg.type = params.type;
        sscanf(payload,"%s %s\n",command,msg.payload);
    } else if(tokens != params.args +1) {
        sprintf(msg.payload,"need %u args: %.10s",params.args,payload);
    } else {
        msg.type = params.type;
        CommandPayload *payload = (CommandPayload *)msg.payload;
        payload->arg1 = arg1;
        payload->arg2 = arg2;
        payload->arg3 = arg3;
    }
    systemQueue.send(&msg);

}

void Command::begin(){
	systemQueue.send(MessageType::Stdout,"Command initialized");
    systemQueue.registerListener(MessageType::Stdin,&readLine);
    systemQueue.registerListener(MessageType::Command,&cmdParser);
}
