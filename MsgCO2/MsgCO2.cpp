#include "MsgCO2.h"
#include "driver/i2c_master.h"
#include "freertos/FreeRTOS.h"


#define I2C_MASTER_TIMEOUT_MS       10000
#define MEAS_CFG 4
#define MEAS_CFG_DEFAULT 0x0
#define MEAS_CFG_CONTINOUS 0x02
#define MEAS_CFG_CALIBRATION 0x0A
#define MEAS_RATE_L 3
#define MEAS_STS 7
#define CO2PPM_H 5
#define CO2PPM_L 6
#define SENS_RST    0x10
#define SENS_RST_WRITE_FORCED_COMPENSATION 0xCF

int MsgCO2::calibrationMeasuresLeft=0;
bool MsgCO2::running=false;


i2c_master_bus_config_t i2c_mst_config = {};
i2c_master_bus_handle_t bus_handle;
i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = 0x28,
        .scl_speed_hz = 100000,
        .scl_wait_us = 0,
        .flags = { .disable_ack_check = 0 },
};
i2c_master_dev_handle_t dev_handle;

void MsgCO2::connect() {
    
    i2c_mst_config.i2c_port = I2C_NUM_0;
    i2c_mst_config.sda_io_num = (gpio_num_t)8;
    i2c_mst_config.scl_io_num = (gpio_num_t)9;
    i2c_mst_config.glitch_ignore_cnt = 7;
    i2c_mst_config.intr_priority = 0;
    i2c_mst_config.trans_queue_depth = 0;
    i2c_mst_config.flags.enable_internal_pullup = true;
    i2c_mst_config.flags.allow_pd = false;
    i2c_mst_config.clk_source = I2C_CLK_SRC_DEFAULT; 

    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));
    int found = 0x105;
    while(0 != found) {
        found = i2c_master_probe(bus_handle, 0x28, 5000);
        systemQueue.send(MessageType::Stdout,"device found: %u",found);
        vTaskDelay(pdMS_TO_TICKS(1000));

    }
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle));
    systemQueue.send(MessageType::Stdout,"device added");

    systemQueue.registerListener(MessageType::OneHz,read);

}

void MsgCO2::disconnect() {
    i2c_master_bus_rm_device(dev_handle);
    i2c_del_master_bus(bus_handle);
    systemQueue.unregisterListener(MessageType::OneHz,read);
}


void MsgCO2::dumpRegisters() {
    uint8_t buffer[2]={0,0};
    uint8_t data[1];
    int status=0;
    for(uint8_t i=0;i<=16;i++) {
        buffer[0]=i;
        status = i2c_master_transmit_receive(dev_handle, (uint8_t *)buffer, 1, data, 1,10);
        systemQueue.send(MessageType::Stdout,"register %u:%u 0x%x",i,status,data[0]);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void MsgCO2::setRegister(uint8_t registerNumber, uint8_t value) {
    uint8_t buffer[2]={registerNumber,value};
    int status=0;

    status = i2c_master_transmit(dev_handle, buffer, 2, 10);
    systemQueue.send(MessageType::Stdout,"set register %u to %x: %u",buffer[0],buffer[1],status);

}

void MsgCO2::calibrate() {
    calibrationMeasuresLeft=5;
    setRegister(MEAS_CFG,MEAS_CFG_CALIBRATION);
    running=true;
} 

void MsgCO2::startMeasure() {
    setRegister(MEAS_RATE_L,5);
    setRegister(MEAS_CFG,MEAS_CFG_CONTINOUS);
    running=true;
}

void MsgCO2::stopMeasure() {
    if(running)
        setRegister(MEAS_CFG,MEAS_CFG_DEFAULT);
    running=false;
}

void MsgCO2::read(Message * msg) {
    if(!running)
        return;
    uint8_t buffer[] = {MEAS_STS};
    uint8_t data[] = {0};
    i2c_master_transmit_receive(dev_handle, (uint8_t *)&buffer, 1, data, 1,10);
    if(data[0]==0) {
        return;
    }

    buffer[0] = CO2PPM_H;
    uint16_t ppm=0;
    uint8_t *ppmp=(uint8_t*)&ppm;
    i2c_master_transmit_receive(dev_handle, (uint8_t *)&buffer, 1, ppmp+1, 1,10);

    buffer[0] = CO2PPM_L;
    i2c_master_transmit_receive(dev_handle, (uint8_t *)&buffer, 1, ppmp, 1,10);
    systemQueue.send(MessageType::CO2Read,4,ppm);
    if(calibrationMeasuresLeft>0) {
        if(calibrationMeasuresLeft==1) {
            setRegister(SENS_RST,SENS_RST_WRITE_FORCED_COMPENSATION);
            systemQueue.send(MessageType::Stdout,"calibration is ready");
            stopMeasure();
        }
        calibrationMeasuresLeft--;
    }
}

void MsgCO2::begin() {
    systemQueue.registerListener(MessageType::co2,command);
    systemQueue.registerListener(MessageType::co2set,setRegisterCommand);

}

void MsgCO2::setRegisterCommand(Message * msg) {
    int registerNumber = *(int*)msg->payload;
    int value = *(((int*)msg->payload)+1);
    setRegister((uint8_t) registerNumber,(uint8_t) value);
}

void MsgCO2::command(Message *msg) {
    int cmd = *(int*)msg->payload;
    switch(cmd) {
        case 0:
            connect();
            break;
        case 1:
            disconnect();
            break;
        case 2:
            dumpRegisters();
            break;
        case 3:
            startMeasure();
            break;
        case 4:
            stopMeasure();
            break;
        case 5:
            calibrate();
            break;
        default:
            systemQueue.send(MessageType::Stdout,"unknown CO2 command: %u",cmd);
    }
}
