#include "MessageQueue.h"

class MsgCO2 {
    protected:
        static int calibrationMeasuresLeft;
        static bool running;
        static void read(Message * msg);
        static void dumpRegisters();
        static void startMeasure();
        static void stopMeasure();
        static void setRegister(uint8_t registerNumber, uint8_t value);
        static void connect();
        static void disconnect();
        static void calibrate();
        static void command(Message * command);
        static void setRegisterCommand(Message *command);
    public:
        static void begin();
};