PROJECT DESCRIPTION:
To develop an energy-efficient smart street lighting system
using ESP32, LDR and PIR sensors.

Brief Idea: Using an LDR to detect ambient light intensity 
and a PIR sensor to detect human movement. 
The ESP32 automatically controls streetlights based on 
surrounding brightness and movement, reducing unnecessary 
electricity consumption.

ENERGY CONSUMPTION CALCULATION:

Assumed power of each streetlight = 30 W
Number of streetlights = 3

Conventional Power:
P = 3 x 30 = 90 W

Smart System Power:
P_smart = (30 x PWM1/255)+ (30 x PWM2/255)+ (30 x PWM3/255)

Energy Consumption:
E = P x t

Percentage Energy Saving:

Saving (%) = [(E_conventional - E_smart)/ E_conventional] x 100

PIN CONFIGURATION:

ESP32          COMPONENT
GPIO 34        LDR Analog Output
GPIO 27        PIR Output

GPIO 18        Streetlight LED 1
GPIO 19        Streetlight LED 2
GPIO 23        Streetlight LED 3

GPIO 25        Relay 1
GPIO 26        Relay 2
GPIO 32        Relay 3

GPIO 21        LCD SDA
GPIO 22        LCD SCL

5V             LCD VCC and Relay VCC
GND            Common Ground


*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
#define LDR 34
#define PIR 27

#define LED1 18
#define LED2 19
#define LED3 23

#define R1 25
#define R2 26
#define R3 32
int threshold = 2000;
int dim = 60;
int full = 255;

int lightValue, motion;

bool night = false;

unsigned long motionStart = 0;
unsigned long lastMotion = 0;
unsigned long lastTime = 0;

float smartEnergy = 0;
float normalEnergy = 0;

int b1 = 0, b2 = 0, b3 = 0;

void setup() {

  Serial.begin(115200);

  pinMode(LDR, INPUT);
  pinMode(PIR, INPUT);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  pinMode(R1, OUTPUT);
  pinMode(R2, OUTPUT);
  pinMode(R3, OUTPUT);

  digitalWrite(R1, HIGH);
  digitalWrite(R2, HIGH);
  digitalWrite(R3, HIGH);

  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.print("SMART STREETLIGHT");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);

  lastTime = millis();
}

void loop() {
  lightValue = analogRead(LDR);
  motion = digitalRead(PIR);

  night = (lightValue >= threshold);
  if (motion == HIGH) {
    if (motionStart == 0) {
      motionStart = millis();
    }
    lastMotion = millis();
  }

  bool detected = (lastMotion != 0 &&
                   millis() - lastMotion < 5000);

  if (night == false) {

    b1 = 0;
    b2 = 0;
    b3 = 0;

    digitalWrite(R1, HIGH);
    digitalWrite(R2, HIGH);
    digitalWrite(R3, HIGH);

    motionStart = 0;
  }
  else {

    digitalWrite(R1, LOW);
    digitalWrite(R2, LOW);
    digitalWrite(R3, LOW);

    if (detected == false) {

      b1 = dim;
      b2 = dim;
      b3 = dim;

      motionStart = 0;
    }

    else {

      b1 = full;

      if (millis() - motionStart >= 700)
        b2 = full;
      else
        b2 = dim;

      if (millis() - motionStart >= 1400)
        b3 = full;
      else
        b3 = dim;
    }
  }

  analogWrite(LED1, b1);
  analogWrite(LED2, b2);
  analogWrite(LED3, b3);
  unsigned long now = millis();

  float time = (now - lastTime) / 3600000.0;

  if (night) {

    smartEnergy +=
      (30.0 * b1 / 255.0 +
       30.0 * b2 / 255.0 +
       30.0 * b3 / 255.0) * time;

    normalEnergy += 90.0 * time;
  }

  lastTime = now;

  float saving = 0;

  if (normalEnergy > 0) {
    saving = (1 - smartEnergy / normalEnergy) * 100;
  }
  lcd.setCursor(0, 0);

  if (!night)
    lcd.print("DAY: LIGHTS OFF ");
  else if (detected)
    lcd.print("NIGHT: MOTION   ");
  else
    lcd.print("NIGHT: NO MOTION");

  lcd.setCursor(0, 1);

  if ((now / 3000) % 2 == 0) {
    lcd.print("Energy:");
    lcd.print(smartEnergy, 3);
    lcd.print("Wh  ");
  }
  else {
    lcd.print("Saving:");
    lcd.print(saving, 1);
    lcd.print("%    ");
  }
  Serial.print("Light: ");
  Serial.print(lightValue);

  Serial.print("\nMotion: ");
  Serial.print(motion);

  Serial.print("\nEnergy: ");
  Serial.print(smartEnergy, 5);

  Serial.print("\nSaving: ");
  Serial.print(saving, 2);
  Serial.println("%");

  delay(500);
}
