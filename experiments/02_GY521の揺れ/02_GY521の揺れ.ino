// みみっちいフィジカルAI 実験2: GY-521で揺れを読む
// 配線
//   GY-521 VCC -> UNO 5V
//   GY-521 GND -> UNO GND
//   GY-521 SCL -> UNO A5
//   GY-521 SDA -> UNO A4
// ライブラリは不要。シリアルモニタを9600bpsで開く。

#include <Wire.h>

const int MPU = 0x68;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  // スリープ解除
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  Serial.println("GY-521 start");
}

void loop() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);  // 加速度データの先頭
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 6, true);

  int16_t ax = Wire.read() << 8 | Wire.read();
  int16_t ay = Wire.read() << 8 | Wire.read();
  int16_t az = Wire.read() << 8 | Wire.read();

  // 16384で割ると「重力の何倍か」になる。静止時は合計が約1.0
  float gx = ax / 16384.0;
  float gy = ay / 16384.0;
  float gz = az / 16384.0;
  float total = sqrt(gx * gx + gy * gy + gz * gz);
  float shake = fabs(total - 1.0);

  Serial.print("x=");
  Serial.print(gx, 2);
  Serial.print(" y=");
  Serial.print(gy, 2);
  Serial.print(" z=");
  Serial.print(gz, 2);
  Serial.print("  total=");
  Serial.print(total, 2);
  Serial.print("  ");
  if (shake < 0.05) {
    Serial.println("静止");
  } else if (shake < 0.30) {
    Serial.println("ゆらゆら");
  } else {
    Serial.println("強く揺れた！");
  }

  delay(200);
}
