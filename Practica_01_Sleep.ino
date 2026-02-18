#include <avr/sleep.h>

volatile bool flagWake = false;

// ISR para la interrupción externa en pin 2
void onInterrupt() {
  flagWake = true;
}

void enterSleep() {
  set_sleep_mode(SLEEP_MODE_PWR_DOWN); // modo bajo consumo
  sleep_enable();
  sleep_cpu(); // aquí se detiene hasta interrupción
  sleep_disable();
}

void setup() {
  pinMode(2, INPUT);
  pinMode(13, OUTPUT);

  // Configurar interrupción en pin 2
  attachInterrupt(digitalPinToInterrupt(2), onInterrupt, CHANGE);
}

void loop() {
  // Reflejar el estado del pin en el LED
  digitalWrite(13, digitalRead(2));

  // Entrar en modo suspensión
  enterSleep();

  // Al despertar, se limpia la bandera
  if (flagWake) {
    flagWake = false;
  }
}