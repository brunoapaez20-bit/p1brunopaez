// Utilizar el sensor de movimiento para detectar la presencia de movimiento en un área determinada la cual activa una secuencia de luces LED RGB para indicar la detección de movimiento.
//Mostrar un color verde para indicar que el área está segura durante el funcionamiento normal (sin movimiento).
//Mostrar un color Rojo cuando se detecte movimiento para indicar que el sistema está activo y que se prenda un buzzer. (con movimiento)
// Definición de pines
const int pinPIR = 2;
const int pinBuzzer = 8;
const int pinRojo = 9;
const int pinAzul = 10;
const int pinVerde = 11;

void setup() {
  pinMode(pinPIR, INPUT);
  pinMode(pinBuzzer, OUTPUT);
  pinMode(pinRojo, OUTPUT);
  pinMode(pinAzul, OUTPUT);
  pinMode(pinVerde, OUTPUT);
  
  Serial.begin(9600);
}

void loop() {
  int movimiento = digitalRead(pinPIR);

  if (movimiento == HIGH) {
     //Movimiento detectado
    establecerColor(255, 0, 0);
    tone(pinBuzzer, 1000);
    Serial.println("¡Movimiento detectado!");
    delay(2000);
    
  } else {
    //Area segura
    establecerColor(0, 255, 0);
    noTone(pinBuzzer);
    Serial.println("Area segura.");
    delay(2000);
  }
}
void establecerColor(int rojo, int verde, int azul) {
  analogWrite(pinRojo, rojo);
  analogWrite(pinVerde, verde);
  analogWrite(pinAzul, azul);
}
