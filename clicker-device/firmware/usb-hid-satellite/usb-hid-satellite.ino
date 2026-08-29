// USB HID衛星ボード ファームウェア
// 対象: ATmega32u4 (Arduino Pro Micro相当、ネイティブUSB)
// 依存ライブラリ: Wire.h, Keyboard.h(標準)
//
// コーディネータ(RP2040)からI2C経由でボタンIDを受け取り、
// 対応するキーストロークをUSB HIDキーボードとして接続先PCへ送出する。
// 4枚のうち何番ポートかは I2C_ADDRESS の値(0x10〜0x13)で決める。
// 実機では基板上のジャンパ/DIPでアドレスを設定できるようにしてもよい。

#include <Wire.h>
#include <Keyboard.h>

// ---- このボードが担当するポート番号(0〜3)。schematic/base-station.md のI2Cアドレス表参照 ----
const uint8_t PORT_INDEX = 0; // ポート1なら0, ポート2なら1, ... 基板ごとに書き換えてビルドする
const uint8_t I2C_ADDRESS = 0x10 + PORT_INDEX;

const uint8_t BUTTON_NEXT = 0;
const uint8_t BUTTON_PREV = 1;
const uint8_t BUTTON_BLACK = 2;
const uint8_t BUTTON_GO = 3;

volatile uint8_t pendingButton = 0xFF; // 0xFF = 未受信
volatile bool hasPending = false;

// docs/architecture.md の「対応キーマッピング」表と対応
void sendKeyForButton(uint8_t buttonId) {
  switch (buttonId) {
    case BUTTON_NEXT:
      Keyboard.press(KEY_PAGE_DOWN);
      Keyboard.releaseAll();
      break;
    case BUTTON_PREV:
      Keyboard.press(KEY_PAGE_UP);
      Keyboard.releaseAll();
      break;
    case BUTTON_BLACK:
      Keyboard.press('b');
      Keyboard.releaseAll();
      break;
    case BUTTON_GO:
      Keyboard.press(' ');
      Keyboard.releaseAll();
      break;
    default:
      break; // 未定義のボタンIDは無視
  }
}

void onI2cReceive(int numBytes) {
  if (numBytes < 1) return;
  uint8_t data = Wire.read();
  while (Wire.available()) Wire.read(); // 余分なバイトは読み捨て
  pendingButton = data & 0x0F;
  hasPending = true;
}

void setup() {
  Wire.begin(I2C_ADDRESS);
  Wire.onReceive(onI2cReceive);
  Keyboard.begin();
}

void loop() {
  if (hasPending) {
    noInterrupts();
    uint8_t buttonId = pendingButton;
    hasPending = false;
    interrupts();

    sendKeyForButton(buttonId);
  }
}
