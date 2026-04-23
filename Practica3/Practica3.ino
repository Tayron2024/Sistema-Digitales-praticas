struct Canal {
  bool estadoActual = LOW;
  bool estadoAnterior = LOW;
  unsigned long tAnterior = 0;
  unsigned long periodo = 0;
  unsigned long tCambio = 0;
  unsigned long tHigh = 0;
  unsigned long tLow = 0;
  float frecuencia = 0;
  float duty = 0;
};

void procesar(int pin, Canal &ch, unsigned long t);
void calcular(Canal &ch);
void imprimir(unsigned long t);
void graficar(unsigned long t);

const int canal1 = 2;
const int canal2 = 3;

Canal ch1, ch2;
unsigned long ultimoPrint = 0;
unsigned long ultimoGraf = 0;

void setup() {
  pinMode(canal1, INPUT);
  pinMode(canal2, INPUT);
  Serial.begin(115200);
}

void loop() {
  unsigned long t = millis();

  procesar(canal1, ch1, t);
  procesar(canal2, ch2, t);

  calcular(ch1);
  calcular(ch2);

  imprimir(t);
  graficar(t);
}

void procesar(int pin, Canal &ch, unsigned long t) {
  ch.estadoActual = digitalRead(pin);

  if (ch.estadoActual && !ch.estadoAnterior) {
    ch.periodo = t - ch.tAnterior;
    ch.tAnterior = t;
  }

  if (ch.estadoActual != ch.estadoAnterior) {
    unsigned long dt = t - ch.tCambio;

    if (ch.estadoActual) ch.tLow = dt;
    else ch.tHigh = dt;

    ch.tCambio = t;
  }

  ch.estadoAnterior = ch.estadoActual;
}
void calcular(Canal &ch) {
  if (ch.periodo > 0) {
    ch.frecuencia = 1000.0 / ch.periodo;
  } else {
    ch.frecuencia = 0;
  }
  unsigned long total = ch.tHigh + ch.tLow;
  if (total > 0) {
    ch.duty = (ch.tHigh * 100.0) / total;
  } else {
    ch.duty = 0;
  }
}

void imprimir(unsigned long t) {
  if (t - ultimoPrint >= 200) {
    ultimoPrint = t;

    Serial.print("F1: ");
    Serial.print(ch1.frecuencia);
    Serial.print(" Hz | D1: ");
    Serial.print(ch1.duty);
    
    Serial.print(" || F2: ");
    Serial.print(ch2.frecuencia);
    Serial.print(" Hz | D2: ");
    Serial.println(ch2.duty);
  }
}

void graficar(unsigned long t) {
  if (t - ultimoGraf >= 50) {
    ultimoGraf = t;
    Serial.print(ch1.estadoActual);
    Serial.print(",");
    Serial.println(ch2.estadoActual +1);
  }
}
