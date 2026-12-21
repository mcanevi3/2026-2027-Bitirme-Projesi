#include "esp_tools.h"

#include <Wire.h>
#include <WiFi.h>
#include <WiFiUDP.h>
#include <ArduinoOTA.h>

#define HARD_SPEED_LIMIT 180
// Main LED
const int RGB_LED_PIN = 3;
// Encoder
const int ENC_PIN_L = 41;
const int ENC_PIN_R = 42;
const int YARIK_SAYISI = 20;
// Buzzer
const int BUZ_PIN = 40;
// Motor
const int MOTOR_BLUE_INB_L = 47;
const int MOTOR_YELLOW_INA_L = 48;
const int MOTOR_YELLOW_IND_R = 45;
const int MOTOR_BLUE_INC_R = 46;
const int PWM_FREQ = 1000;
const int PWM_BITS = 8;

// Pulse counters: changed inside interrupts, so they must be volatile
volatile uint32_t pulse_count_l=0;
volatile uint32_t pulse_count_r=0;
volatile uint32_t last_edge_l_us=0;
volatile uint32_t last_edge_r_us=0;
const uint32_t DEBOUNCE_US = 1000;  // ignore edges closer than 1 ms (sensor chatter)

// Interrupt handlers: one count per LOW->HIGH edge (one slot passing)
void IRAM_ATTR isr_enc_l() {
  uint32_t now = micros();
  if (now - last_edge_l_us > DEBOUNCE_US) {
    pulse_count_l++;
    last_edge_l_us = now;
  }
}
void IRAM_ATTR isr_enc_r() {
  uint32_t now = micros();
  if (now - last_edge_r_us > DEBOUNCE_US) {
    pulse_count_r++;
    last_edge_r_us = now;
  }
}

const char* SSID="Vacuum Cleaner";
const char* PASS="vacuum12";

// OTA (wireless upload) runs on the same access point as the UDP data
const char* OTA_HOSTNAME="vacuum-cleaner";
const char* OTA_PASS="vacuum12";

WiFiUDP udp;
IPAddress AP_IP(192, 168, 4, 1);
IPAddress DATA_IP(192, 168, 4, 255);
const int UDP_PORT = 5005;

int client_count=0;
int client_count_prev=0;

void setup() {
  // Serial
  Serial.begin(115200);
  delay(2000); 


  WiFi.mode(WIFI_AP);
  bool res=WiFi.softAP(SSID, PASS);
  if(!res)Serial.println("Access Point not working!!!");
  AP_IP=WiFi.softAPIP();
  Serial.println(AP_IP);
  Serial.println("Data:");
  Serial.println(DATA_IP);

  // OTA: upload new code over the same Wi-Fi, no USB cable needed
  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASS);
  ArduinoOTA.onStart([]() {
    motor_left_stop();               // never upload with the motors running
    motor_right_stop();
    Serial.println("OTA start");
  });
  ArduinoOTA.onEnd([]() {
    Serial.println("OTA done, rebooting");
  });
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("OTA error %u\n", error);
  });
  ArduinoOTA.begin();

  // Motor init left
  ledcAttach(MOTOR_YELLOW_INA_L, PWM_FREQ, PWM_BITS);
  ledcAttach(MOTOR_BLUE_INB_L, PWM_FREQ, PWM_BITS);
  motor_left_stop();
  // Motor init right
  ledcAttach(MOTOR_YELLOW_IND_R, PWM_FREQ, PWM_BITS);
  ledcAttach(MOTOR_BLUE_INC_R, PWM_FREQ, PWM_BITS);
  motor_right_stop();

  // Encoder
  pinMode(ENC_PIN_L, INPUT_PULLUP);
  pinMode(ENC_PIN_R, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC_PIN_L), isr_enc_l, RISING);
  attachInterrupt(digitalPinToInterrupt(ENC_PIN_R), isr_enc_r, RISING);

  // Buzzer
  pinMode(BUZ_PIN, OUTPUT);
  digitalWrite(BUZ_PIN, HIGH);  // acilista sessiz
  safe(BUZ_PIN);
  digitalWrite(BUZ_PIN, HIGH);  // tekrar sessiz

}

void loop() {

  ArduinoOTA.handle();   // keep this call in every future version, or OTA is lost

  client_count=WiFi.softAPgetStationNum();
  if(client_count>client_count_prev)
  {
    client_count_prev=client_count;
    client_count++;
    safe(BUZ_PIN);

      motor_left_forward(180);
      motor_right_forward(180);
      delay(2000);
      motor_left_stop();  
      motor_right_stop();  

  }
  else{
    client_count--;
    motor_left_stop();  
    motor_right_stop();  
  }

  int res_ENC_L=digitalRead(ENC_PIN_L);
  int res_ENC_R=digitalRead(ENC_PIN_R);
  
  // Snapshot of the counters (32-bit reads are atomic on the ESP32)
  unsigned long t_ms = millis();
  unsigned long count_l = pulse_count_l;
  unsigned long count_r = pulse_count_r;

  udp.beginPacket(DATA_IP, UDP_PORT);
  udp.printf("%lu:%lu:%lu\r\n", t_ms, count_l, count_r);
  udp.endPacket();

  Serial.printf("%lu:%lu:%lu\r\n", t_ms, count_l, count_r);

  led_write(RGB_LED_PIN,0, 0, 40);
  delay(100);
  led_write(RGB_LED_PIN,0, 0, 0);
}


void motor_left_stop()
{
  ledcWrite(MOTOR_YELLOW_INA_L, 0);
  ledcWrite(MOTOR_BLUE_INB_L, 0);
}

void motor_left_back(int speed)
{
  int pwm_ref=speed;
  if (pwm_ref>HARD_SPEED_LIMIT)
  {
    pwm_ref=HARD_SPEED_LIMIT;
  }
  ledcWrite(MOTOR_YELLOW_INA_L, pwm_ref);
  ledcWrite(MOTOR_BLUE_INB_L, 0);
}

void motor_left_forward(int speed)
{
  int pwm_ref=speed;
  if (pwm_ref>HARD_SPEED_LIMIT)
  {
    pwm_ref=HARD_SPEED_LIMIT;
  }
  ledcWrite(MOTOR_YELLOW_INA_L, 0);
  ledcWrite(MOTOR_BLUE_INB_L, pwm_ref);
}

void motor_right_stop()
{
  ledcWrite(MOTOR_YELLOW_IND_R, 0);
  ledcWrite(MOTOR_BLUE_INC_R, 0);
}

void motor_right_back(int speed)
{
  int pwm_ref=speed;
  if (pwm_ref>HARD_SPEED_LIMIT)
  {
    pwm_ref=HARD_SPEED_LIMIT;
  }
  ledcWrite(MOTOR_YELLOW_IND_R, pwm_ref);
  ledcWrite(MOTOR_BLUE_INC_R, 0);
}

void motor_right_forward(int speed)
{
  int pwm_ref=speed;
  if (pwm_ref>HARD_SPEED_LIMIT)
  {
    pwm_ref=HARD_SPEED_LIMIT;
  }
  ledcWrite(MOTOR_YELLOW_IND_R, 0);
  ledcWrite(MOTOR_BLUE_INC_R, pwm_ref);
}
