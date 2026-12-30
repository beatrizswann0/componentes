# TXS0108E (conversor de nível)
 
Converte sinais lógicos entre duas tensões, em 8 canais.

VCCA → Lado de menor tensão
VCCB → Lado de maior tensão
GND → GND comum
OE → GPIO 4 ou VCCA
A1..A8/B1..B8 → Sinais correspondentes

## Cuidados
 
- VCCA: 1,4 a 3,6 V. VCCB: 1,65 a 5,5 V. VCCA não pode ser maior que VCCB.
- OE em nível baixo desliga as saídas.
- A direção automática falha com cargas fortes, fios longos ou pull-ups fortes.
- O nível baixo de entrada precisa ficar abaixo de 0,15 V.
- Para manter desligado durante a energização, ligue OE ao GND por um resistor.

## Teste
 
Com OE em VCCA, aplique nível alto e baixo em A1 e meça B1. Se usar o GPIO 4 no OE, coloque-o em nível alto no código.

Esse teste serve para confirmar que o conversor está funcionando sozinho, antes de ligá-lo ao modem. Ele traduz o nível de um lado para o outro: um "1" na tensão do lado A deve sair como um "1" na tensão do lado B.

Como fazer, usando como exemplo VCCA = 1,8 V e VCCB = 3,3 V:

- Alimente VCCA e VCCB e ligue o GND comum.
- Ligue o OE ao VCCA. O OE é o "liga/desliga" do chip: em nível baixo, as saídas ficam desconectadas.
- Ligue um fio de A1 ao VCCA (nível alto) e meça B1 com o multímetro. Deve marcar cerca de 3,3 V.
- Mude o fio de A1 para o GND (nível baixo) e meça de novo. B1 deve marcar cerca de 0 V.

Não aplique em A1 uma tensão maior que VCCA, ou seja, não ligue 3,3 V ou 5 V nesse lado.

