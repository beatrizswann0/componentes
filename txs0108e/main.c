/*E o GPIO 4? É a alternativa de controlar o OE pelo ESP32, em vez de deixá-lo fixo no VCCA. 
Nesse caso, o conversor só funciona depois que o código colocar o pino em nível alto. Este é o main.c completo para isso:
Crie um projeto para testar o código*/


#include "driver/gpio.h"

#define OE_PIN GPIO_NUM_4

void app_main(void)
{
    gpio_reset_pin(OE_PIN);
    gpio_set_direction(OE_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level(OE_PIN, 1);   // habilita o conversor
}