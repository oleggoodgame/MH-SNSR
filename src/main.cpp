#include <Arduino.h>

#define PIN_R 9
#define PIN_G 11
#define PIN_B 10
#define PIN_SENSOR A0

int baseLight = 0;      

void setAll(bool r, bool g, bool b) {
  digitalWrite(PIN_R, r);
  digitalWrite(PIN_G, g);
  digitalWrite(PIN_B, b);
}

int readAvg() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(PIN_SENSOR);
    delay(2);
  }
  return sum / 10;
}

int measure(bool r, bool g, bool b) {
  setAll(r, g, b);
  delay(30);                      
  int val = 1023 - readAvg();    
  setAll(0, 0, 0);
  int result = val - baseLight;    
  return result < 0 ? 0 : result;
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_R, OUTPUT);
  pinMode(PIN_G, OUTPUT);
  pinMode(PIN_B, OUTPUT);
  setAll(0, 0, 0);
  delay(500);
  baseLight = 1023 - readAvg();    
}

void loop() {
  int r = measure(1, 0, 0);
  int g = measure(0, 1, 0);
  int b = measure(0, 0, 1);

  Serial.print("R=");
  Serial.print(r);
  Serial.print("  G=");
  Serial.print(g);
  Serial.print("  B=");
  Serial.println(b);

  delay(300);
}

// #include <Arduino.h>

// const int PIN_R = 11;
// const int PIN_G = 9;
// const int PIN_B = 10;
// const int PIN_SENSOR = A0;

// void setup() {
//   Serial.begin(9600);
//   pinMode(PIN_R, OUTPUT);
//   pinMode(PIN_G, OUTPUT);
//   pinMode(PIN_B, OUTPUT);
// }

// void test(const char* name, int pin) {
//   digitalWrite(pin, HIGH);
//   delay(500);
//   Serial.print(name);
//   Serial.print(" raw A0 = ");
//   Serial.println(analogRead(PIN_SENSOR));
//   delay(1500);
//   digitalWrite(pin, LOW);
//   delay(500);
// }

// void loop() {
//   test("R", PIN_R);
//   test("G", PIN_G);
//   test("B", PIN_B);
//   Serial.println("---");
// }