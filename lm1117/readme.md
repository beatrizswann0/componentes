# LM1117

Gera uma tensão estável

Ligação sugerida

VIN → 5V
GND → GND comum 
VOUT → Carag de 3.3V

## Cuidados
 
- A entrada precisa ficar cerca de 1,2 V acima da saída.
- Corrente máxima de cerca de 800 mA.
- Aquece: potência = (Vin - Vout) × corrente.
- Use os capacitores de entrada e saída indicados no datasheet.
- Confira a ordem dos pinos no encapsulamento que você tem.
- Entrada máxima de operação: 15 V.
- Na saída, use pelo menos 10 µF de tântalo; na entrada, 10 µF é recomendado.
- No SOT-223: pino 1 = GND/ADJ, 2 = VOUT, 3 = VIN.