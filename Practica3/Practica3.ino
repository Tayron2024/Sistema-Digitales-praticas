// Pines de entrada
const int pinCh1 = 2;   // Canal 1 (555)
const int pinCh2 = 3;   // Canal 2 (Flip-Flop)

// Variables canal 1
int estadoActual1 = LOW;
int estadoAnterior1 = LOW;

unsigned long tiempoAnterior1 = 0;
unsigned long periodo1 = 0;

unsigned long tiempoCambio1 = 0;
unsigned long tHigh1 = 0;
unsigned long tLow1 = 0;

float frecuencia1 = 0;
float duty1 = 0;

// Variables canal 2
int estadoActual2 = LOW;
int estadoAnterior2 = LOW;

unsigned long tiempoAnterior2 = 0;
unsigned long periodo2 = 0;

unsigned long tiempoCambio2 = 0;
unsigned long tHigh2 = 0;
unsigned long tLow2 = 0;

float frecuencia2 = 0;
float duty2 = 0;

void setup() {
  pinMode(pinCh1, INPUT);
  pinMode(pinCh2, INPUT);

  Serial.begin(9600);
}

void loop() {

  unsigned long tiempoActual = millis();
  // CANAL 1
  estadoActual1 = digitalRead(pinCh1);

  if (estadoActual1 == HIGH && estadoAnterior1 == LOW) {
    periodo1 = tiempoActual - tiempoAnterior1;
    tiempoAnterior1 = tiempoActual;

    if (periodo1 > 0) {
      frecuencia1 = 1000.0 / periodo1;
    }
  }

  if (estadoActual1 != estadoAnterior1) {

    if (estadoActual1 == HIGH) {
      tLow1 = tiempoActual - tiempoCambio1;
    } else {
      tHigh1 = tiempoActual - tiempoCambio1;
    }

    tiempoCambio1 = tiempoActual;

    if ((tHigh1 + tLow1) > 0) {
      duty1 = (tHigh1 * 100.0) / (tHigh1 + tLow1);
    }
  }

  estadoAnterior1 = estadoActual1;

  // CANAL 2
  estadoActual2 = digitalRead(pinCh2);

  if (estadoActual2 == HIGH && estadoAnterior2 == LOW) {
    periodo2 = tiempoActual - tiempoAnterior2;
    tiempoAnterior2 = tiempoActual;

    if (periodo2 > 0) {
      frecuencia2 = 1000.0 / periodo2;
    }
  }

  if (estadoActual2 != estadoAnterior2) {

    if (estadoActual2 == HIGH) {
      tLow2 = tiempoActual - tiempoCambio2;
    } else {
      tHigh2 = tiempoActual - tiempoCambio2;
    }

    tiempoCambio2 = tiempoActual;

    if ((tHigh2 + tLow2) > 0) {
      duty2 = (tHigh2 * 100.0) / (tHigh2 + tLow2);
    }
  }

  estadoAnterior2 = estadoActual2;

  // =========================
  // 📊 GRAFICACIÓN EN TIEMPO REAL (Tinkercad)
  // =========================
  Serial.print(estadoActual1);
  Serial.print(",");
  Serial.println(estadoActual2);

  // Mostrar resultados cada 500 ms
  static unsigned long ultimoPrint = 0;

  if (tiempoActual - ultimoPrint >= 500) {
    ultimoPrint = tiempoActual;

    Serial.println("=== CANAL 1 (555) ===");
    Serial.print("Frecuencia: ");
    Serial.print(frecuencia1);
    Serial.println(" Hz");

    Serial.print("Duty: ");
    Serial.print(duty1);
    Serial.println(" %");

    Serial.println("=== CANAL 2 (Flip-Flop) ===");
    Serial.print("Frecuencia: ");
    Serial.print(frecuencia2);
    Serial.println(" Hz");

    Serial.print("Duty: ");
    Serial.print(duty2);
    Serial.println(" %");

    Serial.println("-----------------------------");
  }
}