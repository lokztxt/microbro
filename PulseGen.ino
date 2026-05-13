#include <TM1638plus.h>
#define pin_STB 18
#define pin_CLK 19
#define pin_DIO 21
#define pin_StartSW 0
#define pin_stsLED 2
#define pin_pulseOut22 22
#define pin_pulseOut23 23

int sts_LED = 0;
int Data22 = 0;
int Data23 = 0;
unsigned long startTime;
TM1638plus tm(pin_STB, pin_CLK, pin_DIO, false);

const int PULSE_TIME = 40; // กำหนดความเร็วในการยิงสัญญาณ

void setup() {
  pinMode(pin_StartSW, INPUT_PULLUP);
  pinMode(pin_stsLED, OUTPUT);
  pinMode(pin_pulseOut22, OUTPUT);
  pinMode(pin_pulseOut23, OUTPUT);
  
  // สั่งให้สถานะเริ่มต้นของ Pulse เป็น HIGH
  digitalWrite(pin_pulseOut22, HIGH);
  digitalWrite(pin_pulseOut23, HIGH);
  
  Serial.begin(115200);
  tm.displayBegin();
  tm.brightness(6);
  display_Data(Data22, Data23);
}

void loop() {
  // ตรวจสอบการกดปุ่ม BOOT เพื่อเริ่มยิงสัญญาณ
  if (digitalRead(pin_StartSW) == LOW) {
    pulseGenerate();
  }
  
  uint8_t buttons = tm.readButtons();
  
  if (buttons != 0) {
    Serial.print("Raw Button Value: ");
    Serial.println(buttons);

    // =========================================================
    // โค้ดวัดใจ: ใช้แค่ 4 ปุ่มแรก (S1-S4) ที่มั่นใจว่ากดติดแน่นอน
    // =========================================================

    if (buttons & 0x01) Data22 += 1;     // ปุ่ม S1 : บวกหลักหน่วยให้ D22
    if (buttons & 0x02) Data22 += 10;    // ปุ่ม S2 : บวกหลักสิบให้ D22
    
    if (buttons & 0x04) Data23 += 1;     // ปุ่ม S3 : บวกหลักหน่วยให้ D23
    if (buttons & 0x08) Data23 += 10;    // ปุ่ม S4 : บวกหลักสิบให้ D23
    
    // ป้องกันเลขเกิน 9999 ให้วนกลับเป็น 0
    if (Data22 > 9999) Data22 = 0;
    if (Data23 > 9999) Data23 = 0;
    
    display_Data(Data22, Data23);
    delay(250); // หน่วงเวลาปุ่มกดให้นานขึ้นนิดนึง กันกดติดเบิ้ล
  } else {
    // กระพริบไฟ LED สถานะ
    if (millis() - startTime >= 1500) {
      display_Data(Data22, Data23);
    }
  }
}

void pulseGenerate() {
  // ยิงสัญญาณออกพร้อมกันแบบสมมาตร
  while (Data22 > 0 || Data23 > 0) {
    if (Data22 > 0) digitalWrite(pin_pulseOut22, LOW);
    if (Data23 > 0) digitalWrite(pin_pulseOut23, LOW);
    
    delay(PULSE_TIME); // หน่วงเวลาขาลง
    
    digitalWrite(pin_pulseOut22, HIGH);
    digitalWrite(pin_pulseOut23, HIGH);
    
    if (Data22 > 0) Data22 -= 1;
    if (Data23 > 0) Data23 -= 1;
    
    display_Data(Data22, Data23);
    delay(PULSE_TIME); // หน่วงเวลาขาขึ้นให้ MCS51 อ่านทัน
  }
}

void display_Data(int temp22, int temp23) {
  digitalWrite(pin_stsLED, sts_LED);
  sts_LED = 1 - sts_LED;
  startTime = millis();

  // เซ็ตหน้าจอฝั่งซ้าย (Data22)
  tm.displayHex(3, temp22 % 10); temp22 /= 10;
  tm.displayHex(2, temp22 % 10); temp22 /= 10;
  tm.displayHex(1, temp22 % 10); temp22 /= 10;
  tm.displayHex(0, temp22 % 10);

  // เซ็ตหน้าจอฝั่งขวา (Data23)
  tm.displayHex(7, temp23 % 10); temp23 /= 10;
  tm.displayHex(6, temp23 % 10); temp23 /= 10;
  tm.displayHex(5, temp23 % 10); temp23 /= 10;
  tm.displayHex(4, temp23 % 10);
}