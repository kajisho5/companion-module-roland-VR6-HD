// 本体(受信機)コーディネータ ファームウェア
// 対象: RP2040 (Raspberry Pi Pico / 同等基板, arduino-pico コア)
// 依存ライブラリ: RF24 (https://github.com/nRF24/RF24), Wire.h(標準)
//
// nRF24L01+でクリッカーからのボタンイベントを受信し、
// I2C経由でUSB HID衛星ボード(ポート1〜4)へ配信する。
// マスター/スレーブ構成時は、マスターがRS-485でスレーブへイベントを転送する。
// このスケッチはマスター・スレーブ共通で、DIPスイッチではなく
// ROLE_IS_MASTER の定数(またはジャンパ/追加DIP1bit)で役割を切り替える運用を想定。

#include <SPI.h>
#include <RF24.h>
#include <Wire.h>

// ---- 役割設定 ----
// true: マスター本体(RF受信+RS-485送信) / false: スレーブ本体(RS-485受信のみ)
// 実機では専用DIP1bit等に置き換えて現場で切替可能にすることを推奨。
bool ROLE_IS_MASTER = true;

// ---- ピン割り当て(schematic/base-station.md 準拠) ----
const uint8_t PIN_CE = 9;
const uint8_t PIN_CSN = 10;
const uint8_t PIN_SDA = 4;
const uint8_t PIN_SCL = 5;
const uint8_t PIN_RS485_DE = 2; // DE/RE共通結線
const uint8_t PIN_DIP_CH0 = 15, PIN_DIP_CH1 = 16, PIN_DIP_CH2 = 17, PIN_DIP_CH3 = 18;
const uint8_t PIN_DIP_PORT0 = 19, PIN_DIP_PORT1 = 20, PIN_DIP_PORT2 = 21, PIN_DIP_PORT3 = 22;

const uint8_t BUTTON_NEXT = 0;
const uint8_t BUTTON_PREV = 1;
const uint8_t BUTTON_BLACK = 2;
const uint8_t BUTTON_GO = 3;

const uint8_t MAGIC = 0xC1;
const uint8_t RS485_SYNC = 0x7E;
const uint8_t RS485_END = 0x7F;

RF24 radio(PIN_CE, PIN_CSN);

const uint8_t SATELLITE_I2C_ADDR[4] = {0x10, 0x11, 0x12, 0x13};

uint8_t seqHistory[8];
uint8_t seqHistoryIdx = 0;

struct RfPacket {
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

uint8_t readDip(uint8_t p0, uint8_t p1, uint8_t p2, uint8_t p3) {
  uint8_t v = 0;
  if (digitalRead(p0) == LOW) v |= 0x01;
  if (digitalRead(p1) == LOW) v |= 0x02;
  if (digitalRead(p2) == LOW) v |= 0x04;
  if (digitalRead(p3) == LOW) v |= 0x08;
  return v;
}

uint64_t pipeAddressForChannel(uint8_t ch) {
  return 0xC1C2C3C4D0ULL + ch;
}

bool isDuplicateSeq(uint8_t seq) {
  for (uint8_t i = 0; i < 8; i++) {
    if (seqHistory[i] == seq) return true;
  }
  seqHistory[seqHistoryIdx] = seq;
  seqHistoryIdx = (seqHistoryIdx + 1) % 8;
  return false;
}

void dispatchToSatellites(uint8_t buttonId, uint8_t portEnableMask) {
  for (uint8_t port = 0; port < 4; port++) {
    if (!(portEnableMask & (1 << port))) continue;
    Wire.beginTransmission(SATELLITE_I2C_ADDR[port]);
    Wire.write(buttonId & 0x0F);
    Wire.endTransmission();
  }
}

void rs485SendEvent(uint8_t buttonId, uint8_t seq, uint8_t srcId) {
  uint8_t frame[6];
  frame[0] = RS485_SYNC;
  frame[1] = buttonId;
  frame[2] = seq;
  frame[3] = srcId;
  frame[4] = crc8(frame, 4);
  frame[5] = RS485_END;

  digitalWrite(PIN_RS485_DE, HIGH); // 送信モード
  delayMicroseconds(10);
  Serial1.write(frame, sizeof(frame));
  Serial1.flush();
  delayMicroseconds(10);
  digitalWrite(PIN_RS485_DE, LOW); // 受信モードへ戻す
}

void handleButtonEvent(uint8_t buttonId, uint8_t seq, uint8_t srcId) {
  uint8_t portMask = readDip(PIN_DIP_PORT0, PIN_DIP_PORT1, PIN_DIP_PORT2, PIN_DIP_PORT3);
  dispatchToSatellites(buttonId, portMask);
  if (ROLE_IS_MASTER) {
    rs485SendEvent(buttonId, seq, srcId);
  }
}

void pollRadio() {
  if (!radio.available()) return;
  RfPacket pkt;
  radio.read(&pkt, sizeof(pkt));

  if (pkt.magic != MAGIC) return;
  if (crc8((uint8_t *)&pkt, 4) != pkt.crc8) return;
  if (isDuplicateSeq(pkt.seq)) return;

  uint8_t srcId = readDip(PIN_DIP_CH0, PIN_DIP_CH1, PIN_DIP_CH2, PIN_DIP_CH3);
  handleButtonEvent(pkt.buttonId, pkt.seq, srcId);
}

void pollRs485() {
  static uint8_t buf[6];
  static uint8_t idx = 0;

  while (Serial1.available()) {
    uint8_t b = Serial1.read();
    if (idx == 0 && b != RS485_SYNC) continue; // フレーム先頭同期待ち
    buf[idx++] = b;
    if (idx == 6) {
      idx = 0;
      if (buf[0] == RS485_SYNC && buf[5] == RS485_END && crc8(buf, 4) == buf[4]) {
        if (!isDuplicateSeq(buf[2])) {
          uint8_t portMask = readDip(PIN_DIP_PORT0, PIN_DIP_PORT1, PIN_DIP_PORT2, PIN_DIP_PORT3);
          dispatchToSatellites(buf[1], portMask);
        }
      }
    }
  }
}

void setup() {
  pinMode(PIN_DIP_CH0, INPUT_PULLUP);
  pinMode(PIN_DIP_CH1, INPUT_PULLUP);
  pinMode(PIN_DIP_CH2, INPUT_PULLUP);
  pinMode(PIN_DIP_CH3, INPUT_PULLUP);
  pinMode(PIN_DIP_PORT0, INPUT_PULLUP);
  pinMode(PIN_DIP_PORT1, INPUT_PULLUP);
  pinMode(PIN_DIP_PORT2, INPUT_PULLUP);
  pinMode(PIN_DIP_PORT3, INPUT_PULLUP);
  pinMode(PIN_RS485_DE, OUTPUT);
  digitalWrite(PIN_RS485_DE, LOW); // 通常は受信モード

  Wire.begin(); // I2Cマスターとして初期化(SDA=4, SCL=5はボード側で設定 or Wire.setSDA/setSCL使用)
  Serial1.begin(250000); // RS-485リンク(DMX相当のボーレート)

  radio.begin();
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_HIGH);
  radio.enableAckPayload();

  uint8_t ch = readDip(PIN_DIP_CH0, PIN_DIP_CH1, PIN_DIP_CH2, PIN_DIP_CH3);
  radio.setChannel(2 + ch * 5);
  radio.openReadingPipe(1, pipeAddressForChannel(ch));
  radio.startListening();
}

void loop() {
  if (ROLE_IS_MASTER) {
    pollRadio();
  } else {
    pollRs485();
  }
}
