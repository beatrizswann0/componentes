/*Grava uma linha*/

#include <stdio.h>
#include "esp_err.h"
#include "esp_vfs_fat.h"  //integração do sistema de arquivos FAT com o VFS do ESP32
#include "sdmmc_cmd.h" //comandos para o controlador SD/MMC
#include "driver/sdspi_host.h" //driver para o barramento SPI do SD/MMC
#include "driver/spi_common.h" //driver para o barramento SPI do ESP32

void app_main(void)
{
    sdmmc_host_t host = SDSPI_HOST_DEFAULT();  /*Cria a variável host to tipo sdmmc_host_t e 
    e dizendo para começar com as configurações padrões*/
    

    spi_bus_config_t bus = { /*aqui cria a setrutura chamada bus declaranda de bus
        e mais colocar todos os pins utilizandos e os paramentros*/
        .mosi_io_num = 23, //pino da esp para o sd
        .miso_io_num = 19, //sd para a esp
        .sclk_io_num = 18, //clock
        .quadwp_io_num = -1, //não utilizado 
        /*esses quad são para comunicação em modo quad  que não está sendo utilizado aqui*/
        .quadhd_io_num = -1, //não utilizado
        .max_transfer_sz = 4000, //essa é a quantidade máxima de bytes para trasferência
    };
    ESP_ERROR_CHECK(spi_bus_initialize(host.slot, &bus, SDSPI_DEFAULT_DMA)); /*Inicializa o barramento em SPI
    host.slot identifia o controlador spi
    &bus é o ponteiro para a estrutura de configuração do barramento
    SDSPI_DEFAULT_DMA é o valor padrão para a configuração do DMA (Directory Memory Acess)
    
    O DMA permite que os periféricos acessem a memória diretamente, sem a necessidade de intervenção da CPU. Isso é útil para transferências de dados em alta velocidade, como no caso do SD card.
    o ESP_ERROR_CHECK é uma macro que verifica se a função retornou um código de erro. Se houver um erro, ele imprime uma mensagem e encerra o programa.
    */

    sdspi_device_config_t slot = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot.gpio_cs = 5; //chip select do SD card
    slot.host_id = host.slot; //associa o dispositivo ao controlador SPI

//VFS = VIRTUAL FILE SYSTEM

    esp_vfs_fat_sdmmc_mount_config_t mount = { /*essa parte é para cofigurar o sistema de arquivos*/
        .format_if_mount_failed = false,
        .max_files = 4, //arquvos que podem estar abertos simutaneamente atraés da montagem
        .allocation_unit_size = 16 * 1024,

        /*Montar o sistema de arquivos significa disponibilizar o sistema de arquvios de um dispositivo
        para que o programa posssa acessar seus arquivos e diretórios. Nessse caso utilizando o FAT*/
    };

    sdmmc_card_t *card; //card é um ponteiro para a estrutura que representa o cartão SD/MMC
    ESP_ERROR_CHECK(esp_vfs_fat_sdspi_mount(
        "/sd", //Diretório onde o sistema de arquivos será montado
        &host, //configuração do controlador SPI
        &slot, //configuração do barramento SPI
        &mount, //configuração do sistema de arquivos
        &card)); //endereço do ponteiro que recebrá a estrutura do cartão SD/MMC

    FILE *f = fopen("/sd/teste.txt", "a"); //abre um aqruivo chamado teste.txt no diretório /sd para escrita (append)
    if (f == NULL) {
        printf("Erro ao abrir o arquivo\n");
    } else {
        fprintf(f, "funcionou\n");
        fclose(f);
        printf("Gravado\n");
    }

    //Desmonta o sistema de arquivos e libera os recursos alocados para o cartão SD/MMC
    esp_vfs_fat_sdcard_unmount("/sd", card);
    //Libera os recursos alocados para o barramento SPI
    spi_bus_free(host.slot);
}