// کتابخانه Wire برای ارتباط I2C بین ESP32 و ماژول PCA9685
#include <Wire.h>

// کتابخانه کنترل درایور سروو PCA9685
#include <Adafruit_PWMServoDriver.h>

// کتابخانه Bluepad32 برای اتصال دسته بازی بلوتوثی مثل PS4 به ESP32
#include <Bluepad32.h>


// شماره کانال سروو مفصل اول روی PCA9685
#define SERVO_J1 0

// شماره کانال سروو مفصل دوم روی PCA9685
#define SERVO_J2 2

// شماره کانال سروو مفصل سوم روی PCA9685
#define SERVO_J3 4

// شماره کانال سروو مفصل چهارم روی PCA9685
#define SERVO_J4 6

// شماره کانال سروو مفصل پنجم روی PCA9685
#define SERVO_J5 8

// شماره کانال سروو گیره
#define SERVO_GR 10


// حداقل مقدار PWM برای سرووهای MG90S
#define MG90S_MIN 90

// حداکثر مقدار PWM برای سرووهای MG90S
#define MG90S_MAX 550


// حداقل مقدار PWM برای سرووهای MG996R
#define MG996R_MIN 80

// حداکثر مقدار PWM برای سرووهای MG996R
#define MG996R_MAX 560


// یک اشاره‌گر برای نگهداری اطلاعات دسته متصل‌شده
// در ابتدا هیچ دسته‌ای متصل نیست، بنابراین مقدار آن nullptr است
ControllerPtr myController = nullptr;


// ساخت یک شیء از درایور PCA9685
// آدرس I2C پیش‌فرض ماژول PCA9685 برابر 0x40 است
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);


// مقدار اولیه موقعیت مفصل اول
int dj1 = 350;

// مقدار اولیه موقعیت مفصل دوم
int dj2 = 200;

// مقدار اولیه موقعیت مفصل سوم
int dj3 = 530;

// مقدار اولیه موقعیت مفصل چهارم
int dj4 = 400;

// مقدار اولیه موقعیت مفصل پنجم
int dj5 = 285;

// مقدار اولیه موقعیت گیره
int dgr = 90;


// تابع setup فقط یک بار هنگام روشن شدن ESP32 اجرا می‌شود
void setup() {

  // شروع ارتباط سریال با سرعت 115200 بیت بر ثانیه
  Serial.begin(115200);

  // یک ثانیه صبر می‌کنیم تا Serial آماده شود
  delay(1000);


  // چاپ یک خط خالی در Serial Monitor
  Serial.println();

  // چاپ خط جداکننده
  Serial.println("==============================");

  // چاپ عنوان برنامه
  Serial.println("ESP32 ROBOT ARM");

  // چاپ خط جداکننده
  Serial.println("==============================");


  // راه‌اندازی ماژول PCA9685
  pwm.begin();

  // تنظیم فرکانس PWM روی 50Hz
  // فرکانس مناسب برای اکثر سروو موتورها
  pwm.setPWMFreq(50);

  // کمی صبر برای پایدار شدن PCA9685
  delay(10);

  // اعلام موفقیت‌آمیز بودن راه‌اندازی PCA9685
  Serial.println("PCA9685 OK");


  // راه‌اندازی Bluepad32
  // تابع onConnectedController زمانی اجرا می‌شود که دسته متصل شود
  // تابع onDisconnectedController زمانی اجرا می‌شود که دسته قطع شود
  BP32.setup(&onConnectedController, &onDisconnectedController);

  // اعلام آماده بودن Bluetooth
  Serial.println("Bluetooth OK");

  // اعلام اینکه برنامه منتظر اتصال دسته است
  Serial.println("Waiting for controller...");
}


// تابع loop به صورت مداوم و پشت سر هم اجرا می‌شود
void loop() {

  // دریافت و به‌روزرسانی اطلاعات دسته بازی
  BP32.update();


  // بررسی می‌کنیم آیا دسته‌ای به ESP32 متصل است
  // همچنین مطمئن می‌شویم که اتصال هنوز برقرار است
  if (myController != nullptr && myController->isConnected()) {


    // خواندن محور افقی آنالوگ سمت راست دسته
    // برای کنترل مفصل J1 استفاده می‌شود
    short int rx = myController->axisRX();


    // خواندن محور عمودی آنالوگ سمت راست دسته
    // برای کنترل مفصل J2 استفاده می‌شود
    short int ry = myController->axisRY();


    // خواندن محور عمودی آنالوگ سمت چپ دسته
    // برای کنترل J3 یا J4 استفاده می‌شود
    short int ly = myController->axisY();


    // خواندن محور افقی آنالوگ سمت چپ دسته
    // برای کنترل مفصل J5 استفاده می‌شود
    short int lx = myController->axisX();


    // خواندن وضعیت D-Pad دسته
    // در این برنامه فعلاً از این متغیر استفاده نشده است
    short int dpad = myController->dpad();


    // خواندن میزان فشار دکمه L2
    // در Bluepad32 مقدار brake() مربوط به L2 است
    short int L2 = myController->brake();


    // خواندن میزان فشار دکمه R2
    // در Bluepad32 مقدار throttle() مربوط به R2 است
    short int R2 = myController->throttle();


    // اگر استیک راست به سمت مثبت حرکت کرده باشد
    if (rx > 300) {

      // مقدار موقعیت J1 را یک واحد زیاد می‌کنیم
      dj1++;

    // اگر استیک راست به سمت منفی حرکت کرده باشد
    } else if (rx < -300) {

      // مقدار موقعیت J1 را یک واحد کم می‌کنیم
      dj1--;
    }


    // اگر استیک راست به سمت بالا/مثبت حرکت کند
    if (ry > 300) {

      // مقدار موقعیت J2 را زیاد می‌کنیم
      dj2++;

    // اگر استیک راست به سمت پایین/منفی حرکت کند
    } else if (ry < -300) {

      // مقدار موقعیت J2 را کم می‌کنیم
      dj2--;
    }


    // اگر L2 بیشتر از 500 فشرده شده باشد
    // در این حالت استیک چپ، مفصل J4 را کنترل می‌کند
    if (L2 > 500) {

      // اگر استیک چپ به سمت مثبت حرکت کند
      if (ly > 300) {

        // J4 یک واحد افزایش پیدا می‌کند
        dj4++;

      // اگر استیک چپ به سمت منفی حرکت کند
      } else if (ly < -300) {

        // J4 یک واحد کاهش پیدا می‌کند
        dj4--;
      }


    // اگر L2 کمتر از 200 باشد
    // در این حالت استیک چپ، مفصل J3 را کنترل می‌کند
    } else if (L2 < 200) {

      // اگر استیک چپ به سمت مثبت حرکت کند
      if (ly > 300) {

        // J3 یک واحد افزایش پیدا می‌کند
        dj3++;

      // اگر استیک چپ به سمت منفی حرکت کند
      } else if (ly < -300) {

        // J3 یک واحد کاهش پیدا می‌کند
        dj3--;
      }
    }


    // اگر استیک چپ به سمت مثبت حرکت کند
    if (lx > 300) {

      // موقعیت J5 را یک واحد زیاد می‌کنیم
      dj5++;

    // اگر استیک چپ به سمت منفی حرکت کند
    } else if (lx < -300) {

      // موقعیت J5 را یک واحد کم می‌کنیم
      dj5--;
    }


    // اگر دکمه R1 فشرده شود
    if (myController->r1()) {

      // گیره به مقدار 300 می‌رود
      dgr = 300;

    // اگر R1 فشرده نباشد ولی L1 فشرده باشد
    } else if (myController->l1()) {

      // گیره به مقدار 90 می‌رود
      dgr = 90;
    }


    // محدود کردن مقدار J1
    // اجازه نمی‌دهیم مقدار PWM از محدوده سروو MG996R خارج شود
    dj1 = constrain(dj1, MG996R_MIN, MG996R_MAX);


    // محدود کردن مقدار J2
    // حداکثر مقدار آن 20 واحد کمتر از MAX تعریف‌شده است
    dj2 = constrain(dj2, MG996R_MIN, MG996R_MAX - 20);


    // محدود کردن مقدار J3
    // چون J3 از MG996R استفاده می‌کند
    dj3 = constrain(dj3, MG996R_MIN, MG996R_MAX);


    // محدود کردن مقدار J4
    // چون J4 از سروو MG90S استفاده می‌کند
    dj4 = constrain(dj4, MG90S_MIN, MG90S_MAX);


    // محدود کردن مقدار J5
    // چون J5 از سروو MG90S استفاده می‌کند
    dj5 = constrain(dj5, MG90S_MIN, MG90S_MAX);


    // نمایش مقدار فعلی J3 در Serial Monitor
    // برای مشاهده و تست موقعیت مفصل استفاده شده است
    Serial.println(dj3);
  }


  // ارسال مقدار PWM مربوط به J1 به کانال 0 PCA9685
  pwm.setPWM(SERVO_J1, 0, dj1);


  // ارسال مقدار PWM مربوط به J2 به کانال 2 PCA9685
  pwm.setPWM(SERVO_J2, 0, dj2);


  // ارسال مقدار PWM مربوط به J3 به کانال 4 PCA9685
  pwm.setPWM(SERVO_J3, 0, dj3);


  // ارسال مقدار PWM مربوط به J4 به کانال 6 PCA9685
  pwm.setPWM(SERVO_J4, 0, dj4);


  // ارسال مقدار PWM مربوط به J5 به کانال 8 PCA9685
  pwm.setPWM(SERVO_J5, 0, dj5);


  // ارسال مقدار PWM مربوط به گیره به کانال 10 PCA9685
  pwm.setPWM(SERVO_GR, 0, dgr);
}


// این تابع زمانی اجرا می‌شود که یک دسته بازی به ESP32 متصل شود
void onConnectedController(ControllerPtr ctl) {

  // اگر در حال حاضر هیچ دسته‌ای ذخیره نشده باشد
  if (myController == nullptr) {

    // دسته متصل‌شده را در متغیر myController ذخیره می‌کنیم
    myController = ctl;


    // اعلام اتصال دسته در Serial Monitor
    Serial.println("PS4 CONNECTED");


    // نمایش نام مدل دسته
    Serial.println(ctl->getModelName());
  }
}


// این تابع زمانی اجرا می‌شود که دسته از ESP32 جدا شود
void onDisconnectedController(ControllerPtr ctl) {

  // بررسی می‌کنیم آیا دسته‌ای که قطع شده همان دسته ذخیره‌شده است
  if (myController == ctl) {

    // اشاره‌گر دسته را خالی می‌کنیم
    // یعنی دیگر دسته‌ای متصل نیست
    myController = nullptr;


    // اعلام قطع شدن دسته
    Serial.println("PS4 DISCONNECTED");
  }
}