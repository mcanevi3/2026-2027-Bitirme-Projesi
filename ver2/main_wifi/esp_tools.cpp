#include "esp_tools.h"
#include <Arduino.h> 


//********************************************** */
void led_write(const int RGB_LED_PIN,uint8_t r, uint8_t g, uint8_t b) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  rgbLedWrite(RGB_LED_PIN, r, g, b);
#else
  neopixelWrite(RGB_LED_PIN, r, g, b);
#endif
}
//********************************************** */
// Bir note cal: frekans (Hz), sure (ms)
void note(int pin, int frekans, int sure){
  tone(pin, frekans);
  delay(sure * 0.9);   // notenin %90'i ses
  noTone(pin);
  delay(sure * 0.1);   // %10 sessizlik, notelar birbirine yapismasin
}
// Nokia melodisi (Tarrega - Gran Vals)
void nokia(int pin){
  const int k = 130;  // kisa note (sekizlik)
  const int u = 260;  // uzun note (dortluk)

  note(pin, 659, k); note(pin, 587, k); note(pin, 370, u); note(pin, 415, u);  // Mi Re Fa# Sol#
  note(pin, 554, k); note(pin, 494, k); note(pin, 294, u); note(pin, 330, u);  // Do# Si Re Mi
  note(pin, 494, k); note(pin, 440, k); note(pin, 277, u); note(pin, 330, u);  // Si La Do# Mi
  note(pin, 440, 2 * u);                                        // La

  digitalWrite(pin, HIGH);  // buzzer kapali (dusuk seviye tetiklemeli)
}
//********************************************** */
// Mozart - Rondo alla Turca (Turk Marsi), acilis temasi (basitlestirilmis)
void turkish_march(int pin){
  const int s = 110;  // onaltilik
  const int k = 220;  // sekizlik
  const int u = 440;  // dortluk

  note(pin, 494, s); note(pin, 440, s); note(pin, 415, s); note(pin, 440, s);  // Si La Sol# La
  note(pin, 523, k); delay(k);                                                 // Do (es)
  note(pin, 587, s); note(pin, 523, s); note(pin, 494, s); note(pin, 523, s);  // Re Do Si Do
  note(pin, 659, k); delay(k);                                                 // Mi (es)
  note(pin, 698, s); note(pin, 659, s); note(pin, 622, s); note(pin, 659, s);  // Fa Mi Re# Mi
  note(pin, 988, s); note(pin, 880, s); note(pin, 831, s); note(pin, 880, s);  // Si La Sol# La (tiz)
  note(pin, 988, s); note(pin, 880, s); note(pin, 831, s); note(pin, 880, s);  // Si La Sol# La (tiz)
  note(pin, 1047, u);                                                          // Do (tiz, uzun)
  note(pin, 880, k); note(pin, 1047, k);                                       // La Do
  note(pin, 988, k); note(pin, 880, k); note(pin, 831, k); note(pin, 880, k);  // Si La Sol# La
  note(pin, 659, k); note(pin, 698, k); note(pin, 587, k); note(pin, 523, k);  // Mi Fa Re Do
  note(pin, 494, u);                                                           // Si
  note(pin, 440, u);                                                           // La (bitis)

  digitalWrite(pin, HIGH);  // buzzer kapali
}
//********************************************** */
// Tehlike: yuksek-alcak siren, 3 kez
void danger(int pin){
  for (int i = 0; i < 3; i++) {
    note(pin, 1047, 150);  // Do (tiz)
    note(pin, 740, 150);   // Fa# (gergin aralik)
  }
  digitalWrite(pin, HIGH);  // buzzer kapali
}

// Guvenli: yukari cikan majör akor, sakin
void safe(int pin){
  note(pin, 523, 120);   // Do
  note(pin, 659, 120);   // Mi
  note(pin, 784, 120);   // Sol
  note(pin, 1047, 300);  // Do (tiz, uzun)
  digitalWrite(pin, HIGH);  // buzzer kapali
}
//********************************************** */
