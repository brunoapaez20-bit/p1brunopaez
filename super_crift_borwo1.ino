// Definición de pines
const int pinPot = A0;
const int pinR = 9;
const int pinG = 10;
const int pinB = 11;

int ejercicioAnterior = -1; // Para evitar repetir los aleatorios sin parar

void setup() {
  Serial.begin(9600);
  pinMode(pinR, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(pinB, OUTPUT);
  
  // Semilla para números realmente aleatorios leyendo ruido eléctrico
  randomSeed(analogRead(A1)); 
}

void loop() {
  int lecturaPot = analogRead(pinPot);
  int porcentaje = map(lecturaPot, 0, 1023, 0, 100);
  int ejercicioActual = 0;

  // Selección de ejercicio según el rango del potenciómetro
  if (porcentaje >= 0 && porcentaje < 20) {
    ejercicioActual = 1;
  } else if (porcentaje >= 20 && porcentaje < 40) {
    ejercicioActual = 2;
  } else if (porcentaje >= 40 && porcentaje < 60) {
    ejercicioActual = 3;
  } else if (porcentaje >= 60 && porcentaje < 80) {
    ejercicioActual = 4;
  } else {
    ejercicioActual = 5;
  }

  // Solo ejecuta si cambiaste de rango o si es un ejercicio continuo (1 y 3)
  if (ejercicioActual != ejercicioAnterior || ejercicioActual == 1 || ejercicioActual == 3) {
    ejercicioAnterior = ejercicioActual;
    apagarLED();
    
    Serial.print("\n--- Ejecutando Ejercicio ");
    Serial.print(ejercicioActual);
    Serial.print(" (Pot: ");
    Serial.print(porcentaje);
    Serial.println("%) ---");

    switch (ejercicioActual) {
      case 1: ejercicio1(); break;
      case 2: ejercicio2(); break;
      case 3: ejercicio3(); break;
      case 4: ejercicio4(); break;
      case 5: ejercicio5(); break;
    }
  }
  delay(200);
}

// Función auxiliar para controlar el color RGB
void setColor(int r, int g, int b) {
  analogWrite(pinR, constrain(r, 0, 255));
  analogWrite(pinG, constrain(g, 0, 255));
  analogWrite(pinB, constrain(b, 0, 255));
}

void apagarLED() {
  setColor(0, 0, 0);
}

// ==========================================
// EJERCICIO 1: Multiplicar lista por factor
// ==========================================
void ejercicio1() {
  int listaOriginal[] = {10, 25, 40, 60, 85};
  int tamano = 5;
  int factor = 3;
  int nuevaLista[5];

  for (int i = 0; i < tamano; i++) {
    // Si girás el potenciómetro a otro rango, corta el bucle rápido
    if (map(analogRead(pinPot), 0, 1023, 0, 100) >= 20) return;

    nuevaLista[i] = listaOriginal[i] * factor;
    
    Serial.print("Indice ");
    Serial.print(i);
    Serial.print(" -> Valor multiplicado: ");
    Serial.println(nuevaLista[i]);

    // Prende los 3 colores con el mismo valor (tonos de blanco/gris)
    setColor(nuevaLista[i], nuevaLista[i], nuevaLista[i]);
    delay(1000);
  }
}

// ==========================================
// EJERCICIO 2: Suma y promedio de 10 notas
// ==========================================
void ejercicio2() {
  float notas[10] = {7.5, 8.0, 6.5, 9.0, 8.5, 7.0, 9.5, 8.0, 7.5, 9.0};
  float suma = 0;

  for (int i = 0; i < 10; i++) {
    suma += notas[i];
  }
  float promedio = suma / 10.0;

  Serial.print("Suma total: ");
  Serial.println(suma);
  Serial.print("Promedio: ");
  Serial.println(promedio);

  if (promedio >= 1 && promedio < 6) {
    setColor(255, 0, 0); // Rojo
    Serial.println("LED: Rojo");
  } else if (promedio >= 6 && promedio < 8) {
    setColor(0, 255, 0); // Verde
    Serial.println("LED: Verde");
  } else if (promedio >= 8 && promedio <= 10) {
    setColor(0, 255, 255); // Celeste (Verde + Azul)
    Serial.println("LED: Celeste");
  }
}

// ==========================================
// EJERCICIO 3: 15 enteros (Par / Impar)
// ==========================================
void ejercicio3() {
  int numeros[15] = {12, 7, 4, 9, 22, 15, 8, 3, 10, 11, 6, 19, 2, 5, 14};

  for (int i = 0; i < 15; i++) {
    int potActual = map(analogRead(pinPot), 0, 1023, 0, 100);
    if (potActual < 40 || potActual >= 60) return;

    Serial.print("Numero: ");
    Serial.print(numeros[i]);

    if (numeros[i] % 2 == 0) {
      Serial.println(" -> PAR (Verde)");
      setColor(0, 255, 0);
    } else {
      Serial.println(" -> IMPAR (Rojo)");
      setColor(255, 0, 0);
    }
    delay(600); // Pausa breve para poder distinguir cada número
  }
}

// ==========================================
// EJERCICIO 4: 30 aleatorios y 3 Máximos
// ==========================================
void ejercicio4() {
  int vec[30];
  int max1 = -1, max2 = -1, max3 = -1;

  Serial.print("Vector generado: ");
  for (int i = 0; i < 30; i++) {
    vec[i] = random(0, 256); // 0 a 255 inclusive
    Serial.print(vec[i]);
    Serial.print(" ");

    if (vec[i] > max1) {
      max3 = max2;
      max2 = max1;
      max1 = vec[i];
    } else if (vec[i] > max2) {
      max3 = max2;
      max2 = vec[i];
    } else if (vec[i] > max3) {
      max3 = vec[i];
    }
  }

  Serial.println();
  Serial.print("1er Maximo (R): "); Serial.println(max1);
  Serial.print("2do Maximo (G): "); Serial.println(max2);
  Serial.print("3er Maximo (B): "); Serial.println(max3);

  setColor(max1, max2, max3);
}

// ==========================================
// EJERCICIO 5: 30 aleatorios y 3 Mínimos
// ==========================================
void ejercicio5() {
  int vec[30];
  int min1 = 256, min2 = 256, min3 = 256;

  Serial.print("Vector generado: ");
  for (int i = 0; i < 30; i++) {
    vec[i] = random(0, 256);
    Serial.print(vec[i]);
    Serial.print(" ");

    if (vec[i] < min1) {
      min3 = min2;
      min2 = min1;
      min1 = vec[i];
    } else if (vec[i] < min2) {
      min3 = min2;
      min2 = vec[i];
    } else if (vec[i] < min3) {
      min3 = vec[i];
    }
  }

  Serial.println();
  Serial.print("1er Minimo (R): "); Serial.println(min1);
  Serial.print("2do Minimo (G): "); Serial.println(min2);
  Serial.print("3er Minimo (B): "); Serial.println(min3);

  setColor(min1, min2, min3);
}