#include "esp_tools.h"
// Main LED
const int RGB_LED_PIN = 3;
// Encoder
const int ENC_PIN = 42;
const int YARIK_SAYISI = 20;
volatile unsigned long darbe = 0;
// Buzzer
const int BUZ_PIN = 41;

const int MOTOR_YELLOW_INA = 48;
const int MOTOR_BLUE_INB = 47;
const int PWM_FREQ = 1000;
const int PWM_BITS = 8;

void setup() {

  ledcAttach(MOTOR_YELLOW_INA, PWM_FREQ, PWM_BITS);
  ledcAttach(MOTOR_BLUE_INB, PWM_FREQ, PWM_BITS);
  ledcWrite(MOTOR_YELLOW_INA, 0);
  ledcWrite(MOTOR_BLUE_INB, 0);



  Serial.begin(115200);
  delay(2000); 
  
  pinMode(ENC_PIN, INPUT_PULLUP);
  pinMode(BUZ_PIN, OUTPUT);
  digitalWrite(BUZ_PIN, HIGH);  // acilista sessiz
  safe(BUZ_PIN);
  digitalWrite(BUZ_PIN, HIGH);  // tekrar sessiz


  ledcWrite(MOTOR_YELLOW_INA, 150);
  ledcWrite(MOTOR_BLUE_INB, 0);

  delay(2000);
  ledcWrite(MOTOR_YELLOW_INA, 0);
  ledcWrite(MOTOR_BLUE_INB, 0);

}

void loop() {

  int res_ENC=digitalRead(ENC_PIN);
  
  if(res_ENC==HIGH){
    led_write(RGB_LED_PIN,0, 40, 0); 
  }
  else if(res_ENC==LOW){
    led_write(RGB_LED_PIN,40, 0, 0); 
  }
  else{
    led_write(RGB_LED_PIN,0, 0, 0);     
  }
  delay(10);
}
