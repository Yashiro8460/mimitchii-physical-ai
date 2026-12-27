// みみっちいフィジカルAI 実験3: 顔と揺れの合体
// 配線は実験1+2のまま（ブレッドボードで5Vを分ける）
//   MAX7219: VCC/GND, DIN=12, CS=11, CLK=10
//   GY-521 : VCC/GND, SCL=A5, SDA=A4
// 静止時は瞬き、揺らすとびっくり顔になる。

#include <LedControl.h>
#include <Wire.h>

LedControl lc = LedControl(12, 10, 11, 1);
const int MPU = 0x68;

const byte FACE_OPEN[8] = {
  B00000000, B01100110, B01100110, B00000000,
  B00011000, B00000000, B00000000, B00000000
};
const byte FACE_BLINK[8] = {
  B00000000, B00000000, B01100110, B00000000,
  B00011000, B00000000, B00000000, B00000000
};
// びっくり顔: 目が大きく、口が丸い
const byte FACE_SURPRISE[8] = {
  B01100110, B01100110, B01100110, B00000000,
  B00011000, B00100100, B00011000, B00000000
};

void drawFace(const byte face[8]) {
  for (int row = 0; row < 8; row++) lc.setRow(0, row, face[row]);
}

float readShake() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 6, true);
  int16_t ax = Wire.read() << 8 | Wire.read();
  int16_t ay = Wire.read() << 8 | Wire.read();
  int16_t az = Wire.read() << 8 | Wire.read();
  float gx = ax / 16384.0, gy = ay / 16384.0, gz = az / 16384.0;
  float total = sqrt(gx * gx + gy * gy + gz * gz);
  return fabs(total - 1.0);
}

void setup() {
  Wire.begin();
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  lc.shutdown(0, false);
  lc.setIntensity(0, 2);
  lc.clearDisplay(0);
  drawFace(FACE_OPEN);
}

void loop() {
  static unsigned long lastBlink = 0;
  static unsigned long surpriseUntil = 0;
  unsigned long now = millis();

  if (readShake() > 0.35) {
    drawFace(FACE_SURPRISE);
    surpriseUntil = now + 1200;  // 1.2秒びっくり顔
  }

  if (now < surpriseUntil) {
    delay(50);
    return;
  }

  if (now - lastBlink > 2800) {
    drawFace(FACE_BLINK);
    delay(180);
    drawFace(FACE_OPEN);
    lastBlink = millis();
  }
  delay(50);
}
