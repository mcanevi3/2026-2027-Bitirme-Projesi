#include "esp_tools.h"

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

// UDP: commands come in on CMD_PORT, encoder data goes out on DATA_PORT
WiFiUDP udp_cmd;
WiFiUDP udp_data;
const int CMD_PORT = 5006;
const int DATA_PORT = 5005;
IPAddress client_ip;                 // learned from the first command packet
bool client_known = false;

const unsigned long DEADMAN_MS = 250;      // no drive command for this long -> motors stop
const unsigned long DATA_PERIOD_MS = 10;   // encoder data every 10 ms (100 Hz)
unsigned long last_drive_ms = 0;
unsigned long last_data_ms = 0;
uint32_t seq = 0;

// What the robot is doing now, reported back to the widget
int pwm_l = 0, pwm_r = 0;                  // signed duty actually applied
uint8_t led_r = 0, led_g = 0, led_b = 0;   // colour of the LED on pin 3

void setup() {
  // Serial
  Serial.begin(115200);
  delay(2000); 


  WiFi.mode(WIFI_AP);
  bool res=WiFi.softAP(SSID, PASS);
  if(!res)Serial.println("Access Point not working!!!");
  Serial.println(WiFi.softAPIP());

  // OTA: upload new code over the same Wi-Fi, no USB cable needed
  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASS);
  ArduinoOTA.onStart([]() {
    stop_motors();                   // never upload with the motors running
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
  // Motor init right
  ledcAttach(MOTOR_YELLOW_IND_R, PWM_FREQ, PWM_BITS);
  ledcAttach(MOTOR_BLUE_INC_R, PWM_FREQ, PWM_BITS);
  stop_motors();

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

  // Commands from the widget
  udp_cmd.begin(CMD_PORT);
}

void loop() {

  ArduinoOTA.handle();   // keep this call in every future version, or OTA is lost

  // 1. Read every command that arrived (one text line per UDP packet)
  int packet_size = udp_cmd.parsePacket();
  while (packet_size > 0) {
    char text[64];
    int len = udp_cmd.read(text, sizeof(text) - 1);
    if (len > 0) {
      text[len] = 0;
      client_ip = udp_cmd.remoteIP();   // reply to whoever is sending commands
      client_known = true;
      handle_command(text);
    }
    packet_size = udp_cmd.parsePacket();
  }

  // 2. Deadman: the widget resends the drive command all the time, silence means stop
  if (millis() - last_drive_ms > DEADMAN_MS) {
    stop_motors();
  }

  // 3. Send encoder data (and what the robot is doing) back to the widget
  if (client_known && millis() - last_data_ms >= DATA_PERIOD_MS) {
    last_data_ms = millis();
    // Snapshot of the counters (32-bit reads are atomic on the ESP32)
    unsigned long count_l = pulse_count_l;
    unsigned long count_r = pulse_count_r;

    // Format: seq,millis,count_l,count_r,pwm_l,pwm_r,led_r,led_g,led_b
    udp_data.beginPacket(client_ip, DATA_PORT);
    udp_data.printf("%lu,%lu,%lu,%lu,%d,%d,%d,%d,%d\n",
                    (unsigned long)seq++, millis(), count_l, count_r,
                    pwm_l, pwm_r, led_r, led_g, led_b);
    udp_data.endPacket();
  }
}


// Commands (text lines):
//   D,<left>,<right>   drive, -100..100 percent of HARD_SPEED_LIMIT
//   C,<r>,<g>,<b>      LED colour, 0..255 each
//   B,<n>              buzzer: 1 safe, 2 warning, 3 Nokia, 4 Turkish march
void handle_command(const char* text) {
  int a, b, c;
  if (sscanf(text, "D,%d,%d", &a, &b) == 2) {
    motor_left_drive(constrain(a, -100, 100));
    motor_right_drive(constrain(b, -100, 100));
    last_drive_ms = millis();
  }
  else if (sscanf(text, "C,%d,%d,%d", &a, &b, &c) == 3) {
    led_r = constrain(a, 0, 255);
    led_g = constrain(b, 0, 255);
    led_b = constrain(c, 0, 255);
    led_write(RGB_LED_PIN, led_r, led_g, led_b);
  }
  else if (sscanf(text, "B,%d", &a) == 1) {
    play_melody(a);
  }
}

// Motors first stop, then the melody plays (the loop waits until it is finished)
void play_melody(int n) {
  stop_motors();
  if (n == 1) safe(BUZ_PIN);
  else if (n == 2) danger(BUZ_PIN);
  else if (n == 3) nokia(BUZ_PIN);
  else if (n == 4) turkish_march(BUZ_PIN);

  // Commands that piled up during the melody are old, throw them away
  while (udp_cmd.parsePacket() > 0) {
    char junk[64];
    udp_cmd.read(junk, sizeof(junk) - 1);
  }
  last_drive_ms = millis();
}

// pct is -100..100, as a percentage of HARD_SPEED_LIMIT
void motor_left_drive(int pct) {
  int duty = abs(pct) * HARD_SPEED_LIMIT / 100;
  if (pct > 0)      { motor_left_forward(duty); pwm_l = duty; }
  else if (pct < 0) { motor_left_back(duty);    pwm_l = -duty; }
  else              { motor_left_stop();        pwm_l = 0; }
}

void motor_right_drive(int pct) {
  int duty = abs(pct) * HARD_SPEED_LIMIT / 100;
  if (pct > 0)      { motor_right_forward(duty); pwm_r = duty; }
  else if (pct < 0) { motor_right_back(duty);    pwm_r = -duty; }
  else              { motor_right_stop();        pwm_r = 0; }
}

void stop_motors() {
  motor_left_stop();
  motor_right_stop();
  pwm_l = 0;
  pwm_r = 0;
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
