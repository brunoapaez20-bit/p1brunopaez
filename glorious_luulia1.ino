// Definición de notas compatibles
#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_B4 494
#define NOTE_C5 523
#define NOTE_D5 587
#define NOTE_E5 659
#define REST 0

const int pinBuzzer = 8;
const int btn1 = 2;
const int btn2 = 3;
const int btn3 = 4;

// ==========================================
// MELODÍA 1: Himno de la Alegría (30 notas)
// ==========================================
int melodia1[] = {
  NOTE_E4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4,
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4,
  NOTE_E4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4,
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_D4, NOTE_C4, NOTE_C4
};
int duraciones1[] = {
  4, 4, 4, 4, 4, 4, 4, 4,
  4, 4, 4, 4, 3, 8, 2,
  4, 4, 4, 4, 4, 4, 4, 4,
  4, 4, 4, 4, 3, 8, 2
};

// ==========================================
// MELODÍA 2: Estrellita ¿Dónde Estás? (28 notas)
// ==========================================
int melodia2[] = {
  NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4,
  NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4,
  NOTE_G4, NOTE_G4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4,
  NOTE_G4, NOTE_G4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4
};
int duraciones2[] = {
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2
};

// ==========================================
// MELODÍA 3: Bella Ciao (25 notas)
// ==========================================
int melodia3[] = {
  NOTE_E4, NOTE_A4, NOTE_B4, NOTE_C5, NOTE_A4, REST,
  NOTE_E4, NOTE_A4, NOTE_B4, NOTE_C5, NOTE_A4, REST,
  NOTE_E4, NOTE_A4, NOTE_B4, NOTE_C5, NOTE_B4, NOTE_A4,
  NOTE_C5, NOTE_B4, NOTE_A4, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5
};
int duraciones3[] = {
  8, 8, 8, 8, 4, 4,
  8, 8, 8, 8, 4, 4,
  8, 8, 8, 4, 8, 8,
  4, 8, 8, 4, 4, 4, 2
};

void setup() {
  pinMode(pinBuzzer, OUTPUT);
  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
  pinMode(btn3, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(btn1) == LOW) {
    tocarMelodia(melodia1, duraciones1, 30);
  }
  else if (digitalRead(btn2) == LOW) {
    tocarMelodia(melodia2, duraciones2, 28);
  }
  else if (digitalRead(btn3) == LOW) {
    tocarMelodia(melodia3, duraciones3, 25);
  }
}

void tocarMelodia(int notas[], int duraciones[], int totalNotas) {
  for (int i = 0; i < totalNotas; i++) {
    int duracionNota = 1000 / duraciones[i];
    if (notas[i] != REST) {
      tone(pinBuzzer, notas[i], duracionNota);
    }
    delay(duracionNota * 1.30);
    noTone(pinBuzzer);
  }
}