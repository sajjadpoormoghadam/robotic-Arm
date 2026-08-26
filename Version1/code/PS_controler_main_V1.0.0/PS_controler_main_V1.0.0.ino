#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <Bluepad32.h>

#define SERVO_J1 0
#define SERVO_J2 2
#define SERVO_J3 4
#define SERVO_J4 6
#define SERVO_J5 8
#define SERVO_GR 10

#define MG90S_MIN 90
#define MG90S_MAX 550

#define MG996R_MIN 80
#define MG996R_MAX 560

ControllerPtr myController = nullptr;

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);
Adafruit_SSD1306 display(128, 64, &Wire, -1);
int dj1 = 350;
int dj2 = 200;
int dj3 = 530;
int dj4 = 400;
int dj5 = 285;
int dgr = 90;

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("ESP32 ROBOT ARM");
  pwm.begin();

  pwm.setPWMFreq(50);

  delay(10);

  Serial.println("PCA9685 OK");
  BP32.setup(&onConnectedController, &onDisconnectedController);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();

  showKAR();
  drawJoystickIcon();
}

void loop() {
  BP32.update();

  if (myController != nullptr && myController->isConnected()) {

    short int rx = myController->axisRX();
    short int ry = myController->axisRY();
    short int ly = myController->axisY();
    short int lx = myController->axisX();
    short int dpad = myController->dpad();
    short int L2 = myController->brake();
    short int R2 = myController->throttle();

    if (rx > 300) {
      dj1++;
    } else if (rx < -300) {
      dj1--;
    }
    if (ry > 300) {
      dj2++;
    } else if (ry < -300) {
      dj2--;
    }
    if (L2 > 500) {
      if (ly > 300) {
        dj4++;
      } else if (ly < -300) {
        dj4--;
      }
    } else if (L2 < 200) {
      if (ly > 300) {
        dj3++;
      } else if (ly < -300) {
        dj3--;
      }
    }
    if (lx > 300) {
      dj5++;
    } else if (lx < -300) {
      dj5--;
    }
    if (myController->r1()) {
      dgr = 300;
    } else if (myController->l1()) {
      dgr = 90;
    }
    dj1 = constrain(dj1, MG996R_MIN, MG996R_MAX);
    dj2 = constrain(dj2, MG996R_MIN, MG996R_MAX - 20);
    dj3 = constrain(dj3, MG996R_MIN, MG996R_MAX);
    dj4 = constrain(dj4, MG90S_MIN, MG90S_MAX);
    dj5 = constrain(dj5, MG90S_MIN, MG90S_MAX);
    Serial.println(dj3);
  }


  pwm.setPWM(SERVO_J1, 0, dj1);
  pwm.setPWM(SERVO_J2, 0, dj2);
  pwm.setPWM(SERVO_J3, 0, dj3);
  pwm.setPWM(SERVO_J4, 0, dj4);
  pwm.setPWM(SERVO_J5, 0, dj5);
  pwm.setPWM(SERVO_GR, 0, dgr);
}

void onConnectedController(ControllerPtr ctl) {
  if (myController == nullptr) {
    myController = ctl;
    Serial.println("PS4 CONNECTED");
    Serial.println(ctl->getModelName());
  }
}

void onDisconnectedController(ControllerPtr ctl) {
  if (myController == ctl) {
    myController = nullptr;
    Serial.println("PS4 DISCONNECTED");
  }
}
void showKAR() {
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(38, 25);
  display.print("K.A.R");
  display.display();

  delay(1000);

  for (int i = 255; i >= 0; i -= 4) {
    display.ssd1306_command(SSD1306_SETCONTRAST);
    display.ssd1306_command(i);
    delay(20);
  }

  display.clearDisplay();
  display.display();

  display.ssd1306_command(SSD1306_SETCONTRAST);
  display.ssd1306_command(255);
}


void drawJoystickIcon() {
  display.clearDisplay();
  display.drawRoundRect(39, 5, 50, 48, 9, WHITE);
  int cx = 64;

  display.drawRoundRect(50, 36, 28, 10, 4, WHITE);
  display.drawLine(cx, 37, cx, 22, WHITE);
  display.drawLine(cx + 1, 37, cx + 1, 22, WHITE);

  display.fillCircle(cx, 20, 6, WHITE);
  display.fillCircle(cx, 20, 4, BLACK);
  // display.drawPixel(cx - 2, 18, BLACK);

  display.fillCircle(45, 40, 2, WHITE);
  display.fillCircle(83, 40, 2, WHITE);
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(30, 55);
  display.print("PS controler");
  display.display();
}
