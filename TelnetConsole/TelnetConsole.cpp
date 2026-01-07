#include "TelnetConsole.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_log.h>
#include <lwip/sockets.h>

#define PORT 23            // Change to any port you want
#define BUFFER_SIZE CONFIG_MSG_PAYLOAD_LENGTH

void TelnetConsole::console(Message *msg) {
    send(client_fd, msg->payload, strlen(msg->payload), 0);
    send(client_fd, "\n", 1, 0);
}


void TelnetConsole::begin() {
    systemQueue.registerListener(MessageType::Stdout,console);
    xTaskCreate(telnet_task, "telnet", 4096, NULL, 5, NULL);
}


static const char *TAG = "ECHO_SERVER";


void TelnetConsole::telnet_task(void *pvParameters) {
    int server_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    
    server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);
    if (server_fd < 0) {
        ESP_LOGE(TAG, "Failed to create socket: errno %d", errno);
        vTaskDelete(NULL);
        return;
    }
    
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) != 0) {
        ESP_LOGE(TAG, "Failed to bind socket: errno %d", errno);
        close(server_fd);
        vTaskDelete(NULL);
        return;
    }
    
    if (listen(server_fd, 1) != 0) {
        ESP_LOGE(TAG, "Failed to listen: errno %d", errno);
        close(server_fd);
        vTaskDelete(NULL);
        return;
    }
        
    while (1) {
        // Wait for client connection
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (client_fd < 0) {
            ESP_LOGE(TAG, "Failed to accept connection: errno %d", errno);
            continue;
        }
        
        ESP_LOGI(TAG, "Client connected from %s:%d", 
                inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        
        while (1) {
            // Receive data
            int bytes_received = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
            
            if (bytes_received < 0) {
                ESP_LOGE(TAG, "Error receiving: errno %d", errno);
                break;
            } else if (bytes_received == 0) {
                ESP_LOGI(TAG, "Client disconnected");
                break;
            }
            for(int i=0;i<bytes_received;i++)            
                systemQueue.send(MessageType::Stdin,buffer[i]);
            
        }
        
        // Close client connection
        close(client_fd);
        ESP_LOGI(TAG, "Connection closed, waiting for next client...");
    }
}

int TelnetConsole::client_fd;