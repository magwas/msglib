#include "Command.h"
#include <cstring>
#include "cmdParser.h"

#ifndef COMMAND_TABLE
    #error "please define COMMAND_TABLE with some ENTRY(string,type,#args)"
#endif

const char* formatStrings[] = {
#define ENTRY(type,value,args,help) "c" #type "=" #value " " args,
COMMAND_TABLE
#undef ENTRY
    NULL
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


void Command::help() {
    #define ENTRY(type,value,args,help) systemQueue.send(MessageType::Stdout, #type "(" #value ") " args);systemQueue.send(MessageType::Stdout, "\t" help);
    COMMAND_TABLE
    #undef ENTRY
}

int Command::parseCommand(char *payload, Message* msg) {
    return parseInput((char **)formatStrings,payload, (char*) msg);
}

void Command::cmdParser(Message * message) {
    Message msg;
    char * payload=message->payload;
    msg.type=MessageType::None;
    int parsed = parseCommand(payload,&msg);
    if(0==parsed) {
        help();
    }
    printf("message type=%u, arg=%u\n",(int)msg.type,*(int*)(msg.payload));
    if(msg.type != MessageType::None)
        systemQueue.send(&msg);
}

void Command::messageToString(Message *msg,char *buffer) {
    reconstructInput((char **)formatStrings, (char*)msg, buffer);
}

void Command::begin(){
	systemQueue.send(MessageType::Stdout,"Command initialized");
    systemQueue.registerListener(MessageType::Stdin,&readLine);
    systemQueue.registerListener(MessageType::Command,&cmdParser);
}
