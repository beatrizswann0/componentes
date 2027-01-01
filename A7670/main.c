//Ligue o modem e use este `main.c` completo; a resposta esperada é `OK`:
 
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>
#include <string.h>
#include "driver/uart.h"
#include "esp_err.h"
 
#define PORTA UART_NUM_1 //define a porta uart a ser utilizada
 
void app_main(void)
{
    uart_config_t cfg = { //determina as configurações da porta uart
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE, //desativa a verificação de paridade, 
        .stop_bits = UART_STOP_BITS_1, //
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,//
    };
    ESP_ERROR_CHECK(uart_driver_install(PORTA, 1024, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(PORTA, &cfg));
    ESP_ERROR_CHECK(uart_set_pin(PORTA, 33, 32, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
 
    while (1) {
        const char *cmd = "AT\r\n";
        uart_write_bytes(PORTA, cmd, strlen(cmd));
        uint8_t buf[128];
        int n = uart_read_bytes(PORTA, buf, sizeof(buf) - 1, pdMS_TO_TICKS(1000));
        if (n > 0) {
            buf[n] = '\0';
            printf("%s", (char *)buf);
        } else {
            printf("Sem resposta\n");
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

//Próximos passos:
/*Com o manual A76XX AT Command, teste AT+CPIN? (chip), AT+CSQ (sinal) 
e AT+CEREG? (registro na rede).*/