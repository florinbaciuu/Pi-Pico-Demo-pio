#include <Arduino.h>

// ---------------------------------------
// ---------------------------------------



TaskHandle_t blinkTask;

//------------

void blink(void *param) {
  (void) param;
  delay(500);
  pinMode(LED_BUILTIN, OUTPUT);
  while (true) {
    digitalWrite(LED_BUILTIN, LOW);
    delay(750);
    digitalWrite(LED_BUILTIN, HIGH);
    delay(250);
  }
}

// ---------------------------------------

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.printf("Starting Core 0\n");
  xTaskCreate(blink, "BLINK", 256, nullptr, 1, &blinkTask);
#if defined(PICO_CYW43_SUPPORTED)
  // The PicoW WiFi chip controls the LED, and only core 0 can make calls to it safely
  vTaskCoreAffinitySet(blinkTask, 1 << 0);
#endif
}

// ---------------------------------------

// Running on core1
void setup1() {
  delay(3000);
  Serial.printf("Starting Core 1\n");
}

// ---------------------------------------


void loop() {
  // put your main code here, to run repeatedly:
  Serial.printf("Core temperature: %2.1fC\n", (double)analogReadTemp());
  delay(1000);
}

// ---------------------------------------


void loop1() {
  
  Serial.printf("Hello World on Core 1...\n");
  delay(1000);
}

// ---------------------------------------