// みみっちいフィジカルAI 実験1: 8x8 LEDの目
// 配線 (ELEGOO説明書 Lesson 15 どおり)
//   MAX7219モジュール VCC -> UNO 5V
//   MAX7219モジュール GND -> UNO GND
//   MAX7219モジュール DIN -> UNO 12
//   MAX7219モジュール CS  -> UNO 11
//   MAX7219モジュール CLK -> UNO 10
// ライブラリ: LedControl (Arduino IDEのライブラリマネージャで入れる)

#include <LedControl.h>

// LedControl(データ=DIN, クロック=CLK, 選択=CS, 台数)
LedControl lc = LedControl(12, 10, 11, 1);

// 顔のパターン。1行が横8個ぶんで、1が光る点。
// 向きが違ったら、あとで一緒に直す。
const byte FACE_OPEN[8] = {
  B00000000,
  B01100110,  // 目
  B01100110,  // 目
  B00000000,
  B00011000,  // 小さい口
  B00000000,
  B00000000,
  B00000000
};

const byte FACE_BLINK[8] = {
  B00000000,
  B00000000,
  B01100110,  // 細い目
  B00000000,
  B00011000,
  B00000000,
  B00000000,
  B00000000
};

void drawFace(const byte face[8]) {
  for (int row = 0; row < 8; row++) {
    lc.setRow(0, row, face[row]);
  }
}

void setup() {
  lc.shutdown(0, false);  // スリープ解除
  lc.setIntensity(0, 2);  // 明るさは控えめ (0〜15)。電気を食いすぎないため
  lc.clearDisplay(0);
  drawFace(FACE_OPEN);
}

void loop() {
  delay(2800);            // 2.8秒、目を開けている
  drawFace(FACE_BLINK);   // 瞬き
  delay(180);
  drawFace(FACE_OPEN);
}
