// Pines de los LEDs
const int LED_PINS[] = {2, 3, 4, 5, 6, 7};
const int NUM_LEDS = 6;

// Pin del botón
const int BOTON_PIN = 8;

// Variables de control
int patronActual = 0;
bool estadoBotonAnterior = LOW;
unsigned long ultimoTiempoBoton = 0;
const int debounceDelay = 200;

void setup() {
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }

  pinMode(BOTON_PIN, INPUT);
  randomSeed(analogRead(0));
}

void loop() {
  leerBoton();

  // while para mantener el patrón activo mientras no cambie
  while (true) {

    leerBoton(); // Permite salir del while si cambia el patrón

    switch (patronActual) {
      case 0: patronSecuencia(); break;
      case 1: patronPersecucion(); break;
      case 2: patronParpadeo(); break;
      case 3: patronAleatorio(); break;
      case 4: patronOnda(); break;
    }

    // Si cambia el patrón, salir del while
    if (cambioDetectado()) {
      break;
    }
  }
}

// Detecta cambio de patrón
bool cambioDetectado() {
  static int patronAnterior = -1;

  if (patronAnterior != patronActual) {
    patronAnterior = patronActual;
    return true;
  }
  return false;
}

// Boton (anti rebote)
void leerBoton() {
  bool estadoBoton = digitalRead(BOTON_PIN);

  if (estadoBoton == HIGH && estadoBotonAnterior == LOW) {
    if (millis() - ultimoTiempoBoton > debounceDelay) {
      patronActual = (patronActual + 1) % 5;
      ultimoTiempoBoton = millis();
    }
  }

  estadoBotonAnterior = estadoBoton;
}

// Patrones

void patronSecuencia() {
  int i = 0;

  while (i < NUM_LEDS) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(150);
    digitalWrite(LED_PINS[i], LOW);
    i++;
  }
}

void patronPersecucion() {
  // for (ida)
  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(100);
    digitalWrite(LED_PINS[i], LOW);
  }

  // while (vuelta)
  int i = NUM_LEDS - 2;
  while (i > 0) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(100);
    digitalWrite(LED_PINS[i], LOW);
    i--;
  }
}

void patronParpadeo() {
  // for para encender
  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(LED_PINS[i], HIGH);
  }

  // while como pausa controlada
  unsigned long inicio = millis();
  while (millis() - inicio < 300) {}

  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(LED_PINS[i], LOW);
  }

  inicio = millis();
  while (millis() - inicio < 300) {}
}

void patronAleatorio() {
  int repeticiones = 0;

  // while para repetir efecto varias veces
  while (repeticiones < 5) {
    int led = random(0, NUM_LEDS);
    digitalWrite(LED_PINS[led], HIGH);
    delay(100);
    digitalWrite(LED_PINS[led], LOW);
    repeticiones++;
  }
}

void patronOnda() {
  // for encendido
  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(100);
  }

  // while apagado
  int i = 0;
  while (i < NUM_LEDS) {
    digitalWrite(LED_PINS[i], LOW);
    delay(100);
    i++;
  }
}