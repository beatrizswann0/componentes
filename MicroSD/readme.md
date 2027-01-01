# MicroSD

Armazena dados por SPI (Serial Peripheral Interface)

## Ligação Sugerida

- MOSI → GPIO 23
- MISO → GPIO 19
- SCK → GPIO 18
- CS  → GPIO 5
- VCC → 5V
- GND → GND

## Cuidados
 
- O módulo tem regulador de 3,3 V e conversão de nível: alimente com 5 V.
- Formate o cartão em FAT32.
- Use fios curtos.