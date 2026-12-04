// Definición de pines PWM
const int pinRojo = 9;
const int pinAzul = 10;
const int pinVerde = 11;

void setup() {
  pinMode(pinRojo, OUTPUT);
  pinMode(pinVerde, OUTPUT);
  pinMode(pinAzul, OUTPUT);
}

void loop() {
  // Recorre las 16.777.216 combinaciones (256 x 256 x 256)
  // Nota: Para ver el cambio rápido en Tinkercad, podés cambiar "++" por "+= 15"
  for (int r = 0; r <= 255; r++) {
    for (int g = 0; g <= 255; g++) {
      for (int b = 0; b <= 255; b++) {
        
        analogWrite(pinRojo, r);
        analogWrite(pinVerde, g);
        analogWrite(pinAzul, b);
        
        // Pausa mínima para que el simulador procese el color
        delayMicroseconds(100); 
      }
    }
  }
}


