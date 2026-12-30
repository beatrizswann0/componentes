## ESP 32

Microcontrolador da placa: controla os outros componentes.

## Cuidados
 
- Os GPIOs trabalham em 3,3 V e não toleram 5 V.
- GPIO 6 a 11 são usados pela flash.
- GPIO 0, 2, 5, 12 e 15 afetam o boot (strapping).
- Alimentação de 2,3 a 3,6 V; o recomendado é 3,3 V com fonte de pelo menos 500 mA.
- GPIO 34 a 39 são só de entrada (nas placas comuns, saem apenas 34, 35, 36 e 39).
- O GPIO 5 (CS do MicroSD nesta sugestão) é pino de strapping: não o force em nível baixo no boot sem necessidade.