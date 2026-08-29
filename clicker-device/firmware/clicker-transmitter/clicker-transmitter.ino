// クリッカー(送信機)ファームウェア
// 対象: ATmega328P (3.3V/8MHz, Arduino Pro Mini互換)
// 依存ライブラリ: RF24 (https://github.com/nRF24/RF24)
//
// ボタン(NEXT/PREV/BLACK/GO)を押すとnRF24L01+経由でRFパケットを送信する。
// 無操作時はPWR_DOWNスリープに入り、ボタン割り込みで復帰する省電力設計。

#include <SPI.h>
#include <RF24.h>
#include <avr/sleep.h>
#include <avr/power.h>
#include <avr/interrupt.h>

// ---- ピン割り当て(schematic/clicker-transmitter.md 準拠) ----
const uint8_t PIN_CE = 9;
const uint8_t PIN_CSN = 10;
const uint8_t PIN_BTN_NEXT = 2;   // 外部割り込み対応(INT0)
const uint8_t PIN_BTN_PREV = 3;   // 外部割り込み対応(INT1)
const uint8_t PIN_BTN_BLACK = A0;
const uint8_t PIN_BTN_GO = A1;
const uint8_t PIN_DIP0 = A2;
const uint8_t PIN_DIP1 = A3;
const uint8_t PIN_DIP2 = A4;
const uint8_t PIN_DIP3 = A5;
const uint8_t PIN_LED_RED = 5;
const uint8_t PIN_LED_GREEN = 6;

const uint8_t BUTTON_NEXT = 0;
const uint8_t BUTTON_PREV = 1;
const uint8_t BUTTON_BLACK = 2;
const uint8_t BUTTON_GO = 3;

const uint8_t MAGIC = 0xC1;
const uint8_t MAX_RETRIES = 3;
const uint16_t BATTERY_LOW_MV = 2600; // 単3×2本で2.6Vを下回ったら低電圧警告

RF24 radio(PIN_CE, PIN_CSN);
volatile bool wakeFlag = false;
uint8_t seq = 0;

struct Packet {
  uint8_t magic;
  uint8_t buttonId;
  uint8_t seq;
  uint8_t batteryLow;
  uint8_t crc8;
};

uint8_t crc8(const uint8_t *data, uint8_t len) {
  uint8_t crc = 0x00;
  for (uint8_t i = 0; i < len; i++) {
    crc ^= data[i];
    for (uint8_t b = 0; b < 8; b++) {
      crc = (crc & 0x80) ? (crc << 1) ^ 0x07 : (crc << 1);
    }
  }
  return crc;
}

uint8_t readDipChannel() {
  uint8_t v = 0;
  if (digitalRead(PIN_DIP0) == LOW) v |= 0x01;
  if (digitalRead(PIN_DIP1) == LOW) v |= 0x02;
  if (digitalRead(PIN_DIP2) == LOW) v |= 0x04;
  if (digitalRead(PIN_DIP3) == LOW) v |= 0x08;
  return v; // DIP ON = GND = bit立てる
}

uint64_t pipeAddressForChannel(uint8_t ch) {
  return 0xC1C2C3C4D0ULL + ch;
}

void configureRadioForChannel(uint8_t ch) {
  radio.setChannel(2 + ch * 5);
  uint64_t addr = pipeAddressForChannel(ch);
  radio.openWritingPipe(addr);
}

bool readBatteryLow() {
  // 簡易実装: 内蔵1.1Vリファレンスに対するVCC測定はボード依存のため、
  // 実機では抵抗分圧+ADCで電池電圧を測定するか、ボード固有の
  // readVcc() 相当のルーチンに差し替えること。ここではプレースホルダとして常にfalse。
  return false;
}

void wakeISR() {
  wakeFlag = true;
}

void goToSleep() {
  digitalWrite(PIN_LED_GREEN, LOW);
  radio.powerDown();
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  sleep_enable();
  attachInterrupt(digitalPinToInterrupt(PIN_BTN_NEXT), wakeISR, LOW);
  attachInterrupt(digitalPinToInterrupt(PIN_BTN_PREV), wakeISR, LOW);
  sleep_cpu();
  // ---- ここで割り込みにより復帰 ----
  sleep_disable();
  detachInterrupt(digitalPinToInterrupt(PIN_BTN_NEXT));
  detachInterrupt(digitalPinToInterrupt(PIN_BTN_PREV));
  radio.powerUp();
  delay(5); // nRF24L01のpowerUp安定待ち
}

bool sendButton(uint8_t buttonId) {
  Packet pkt;
  pkt.magic = MAGIC;
  pkt.buttonId = buttonId;
  pkt.seq = seq++;
  pkt.batteryLow = readBatteryLow() ? 1 : 0;
  pkt.crc8 = crc8((uint8_t *)&pkt, 4);

  bool ok = false;
  for (uint8_t attempt = 0; attempt < MAX_RETRIES && !ok; attempt++) {
    ok = radio.write(&pkt, sizeof(pkt));
    if (!ok) delay(5);
  }
  return ok;
}

void flashResult(bool ok) {
  if (ok) {
    digitalWrite(PIN_LED_GREEN, HIGH);
    delay(80);
    digitalWrite(PIN_LED_GREEN, LOW);
  } else {
    for (uint8_t i = 0; i < 3; i++) {
      digitalWrite(PIN_LED_RED, HIGH);
      delay(80);
      digitalWrite(PIN_LED_RED, LOW);
      delay(80);
    }
  }
}

void setup() {
  pinMode(PIN_BTN_NEXT, INPUT_PULLUP);
  pinMode(PIN_BTN_PREV, INPUT_PULLUP);
  pinMode(PIN_BTN_BLACK, INPUT_PULLUP);
  pinMode(PIN_BTN_GO, INPUT_PULLUP);
  pinMode(PIN_DIP0, INPUT_PULLUP);
  pinMode(PIN_DIP1, INPUT_PULLUP);
  pinMode(PIN_DIP2, INPUT_PULLUP);
  pinMode(PIN_DIP3, INPUT_PULLUP);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);

  radio.begin();
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_HIGH);
  radio.setRetries(3, 5);
  radio.enableAckPayload();
  configureRadioForChannel(readDipChannel());
  radio.stopListening();
}

void loop() {
  uint8_t currentChannel = readDipChannel();
  static uint8_t lastChannel = 0xFF;
  if (currentChannel != lastChannel) {
    configureRadioForChannel(currentChannel);
    lastChannel = currentChannel;
  }

  bool anyPressed = false;
  if (digitalRead(PIN_BTN_NEXT) == LOW) {
    flashResult(sendButton(BUTTON_NEXT));
    anyPressed = true;
  } else if (digitalRead(PIN_BTN_PREV) == LOW) {
    flashResult(sendButton(BUTTON_PREV));
    anyPressed = true;
  } else if (digitalRead(PIN_BTN_BLACK) == LOW) {
    flashResult(sendButton(BUTTON_BLACK));
    anyPressed = true;
  } else if (digitalRead(PIN_BTN_GO) == LOW) {
    flashResult(sendButton(BUTTON_GO));
    anyPressed = true;
  }

  if (anyPressed) {
    while (digitalRead(PIN_BTN_NEXT) == LOW || digitalRead(PIN_BTN_PREV) == LOW ||
           digitalRead(PIN_BTN_BLACK) == LOW || digitalRead(PIN_BTN_GO) == LOW) {
      delay(10); // 簡易チャタリング/離すまでの待ち
    }
  } else {
    goToSleep();
  }
}
