#include "TelnetConsole.h"

void TelnetConsole::callback(Message *msg) {

}

void TelnetConsole::begin() {
    systemQueue.registerListener(MessageType::Stdin,callback);
}