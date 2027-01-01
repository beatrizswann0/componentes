# A7670

Modem 4G controlado por comandos AT via UART.

Ligação sugerida

- TXD → Gpio 32 rx
- RXD → Gpio 33 tx 
- VBAT → Fonte própria
- PWRKEY → Coforme o hardware desing
- GND → GND comum

## Cuidados
 
- Essas tensões valem para o módulo puro. Placas prontas podem ter outra alimentação.
- VBAT típico de 3,8 V; abaixo de 3,4 V o módulo desliga.
- A fonte precisa suportar picos de 2,8 A, com queda máxima de 300 mV e pelo menos 300 µF junto ao VBAT.
- A UART do módulo puro é de 1,8 V: use conversor de nível.
- Ligue a antena antes de usar a rede.
- O módulo liga puxando o PWRKEY para baixo; veja os tempos no Hardware Design. Não coloque capacitor acima de 10 nF nele.
- Para uso no Brasil, confira as bandas do seu modelo (o A7670SA inclui a B28).