#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>
#include "driver/twai.h"
#include "esp_err.h"

void app_main(void)
{
    //Define as configurações do rx,tx e do filtro para o barramento can(modod de operação sem confirmação de recebimento)
    twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(GPIO_NUM_21, GPIO_NUM_22, TWAI_MODE_NO_ACK); 
    //Define a velocidade de trasnmissão do barramento can
    twai_timing_config_t tm = TWAI_TIMING_CONFIG_500KBITS();
    //Define o filtro para aceitar todas as mensagens do barramento can
    twai_filter_config_t fl = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    //instala o driver do twai can com as configurações definidas acima
    ESP_ERROR_CHECK(twai_driver_install(&g, &tm, &fl));
    //o controlador aceitará todas as mensaegns recebdas independente do identificador da mensagem, ou seja, não haverá filtragem de mensagens.
    ESP_ERROR_CHECK(twai_start());
    

    while (1) {

        //Cria uma mensagem twai com identificador 0x123, tamanho de dados 1 e valor 42
        twai_message_t tx = { .identifier = 0x123, .data_length_code = 1, .data = {42}, .self = 1 };
        twai_message_t rx;//Cria uma mensagem twai para receber a mensagem do barramento can
        if (twai_transmit(&tx, pdMS_TO_TICKS(100)) == ESP_OK && twai_receive(&rx, pdMS_TO_TICKS(100)) == ESP_OK) {
            //Se a mensagem for recebida com sucesso vai dar um print do valor recebido no barramento can
            printf("Recebido: %d\n", rx.data[0]);
        } else {
            printf("Falha\n");
        }
        vTaskDelay(pdMS_TO_TICKS(1000));//Aguarda 1 segundo antes de enviar a próxima mensagem
    }
}