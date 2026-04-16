const int LED_PIN = 13;

byte estadoLed = 0;
int contador = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);

  Serial.println("=== Operaciones Bitwise ===");

  byte a = 5;   // 00000101
  byte b = 3;   // 00000011

  Serial.print("a AND b: ");
  Serial.println(a & b, BIN);
  Serial.print("a OR b: ");
  Serial.println(a | b, BIN);
  Serial.print("a XOR b: ");
  Serial.println(a ^ b, BIN);
  Serial.print("NOT a: ");
  Serial.println(~a, BIN);
  Serial.print("a << 1: ");
  Serial.println(a << 1, BIN);
  Serial.print("a >> 1: ");
  Serial.println(a >> 1, BIN);

  estadoLed = estadoLed | (1 << 0);
}

void loop() {

  estadoLed = estadoLed ^ 0b00000001;

  if ((estadoLed & 1) == 1) {
    digitalWrite(LED_PIN, HIGH); 
  } else {
    digitalWrite(LED_PIN, LOW); 
  }

  delay(500);

  contador = (contador + 1) % 8;

  Serial.print("Shift: ");
  Serial.println(1 << contador, BIN);

  delay(500);
}
