# MINI-360 (regulador buck)

Reduz a tensão de entrada com pouca perda (Regulador de Tensão)

DC-DC (Corrente contínua para corrente contínua)

## Exemplos de uso

- Bateria de 12V → converter para 5V para alimentar um microcontrolador (buck).

- Bateria de 3,7V → converter para 5V para alimentar um módulo USB (boost).

## Ligação 

IN+ / IN- → Fonte de entrada
OUT+/ OUT- → Carga, depois do ajuste

## Cuidados
 
- Ajuste o trimpot antes de ligar a carga.
- Entrada de 4,75 a 23 V; saída de 1 a 17 V.
- Corrente contínua de 1,8 A (pico de 3 A).
- Deixe a entrada pelo menos 2 V acima da saída.
- Não inverta a polaridade.
- O A7670 pode puxar picos de 2,8 A: não o alimente só com este módulo sem validar a queda de tensão.

