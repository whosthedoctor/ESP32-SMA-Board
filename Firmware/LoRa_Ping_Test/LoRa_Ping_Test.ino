//LoRa ping
#include <RadioLib.h>
#include <SPI.h>

#define PIN_SCK   4
#define PIN_MISO  5
#define PIN_MOSI  6
#define PIN_NSS   7
#define PIN_DIO1  1
#define PIN_NRST  0
#define PIN_BUSY  3
#define PIN_TXEN  2
#define PIN_BOOT  9

#define FREQ_MHZ 2440.0
#define TX_DBM -5
#define TX_DBM_MAX 0

Module* mod = new Module(PIN_NSS, PIN_DIO1, PIN_NRST, PIN_BUSY, SPI);
SX1280 radio(mod);

volatile bool flag = false;
bool txMode = false;
uint32_t count = 0;

void IRAM_ATTR onDio1() { flag = true; }

void halt(const char* what, int16_t s) {
  while (true) { Serial.printf("%s failed, code %d\n", what, s); delay(2000); }
}

void startRx() {
  int16_t s = radio.startReceive();
  if (s != RADIOLIB_ERR_NONE) Serial.printf("startReceive failed, code %d\n", s);
}

void setMode(bool tx) {
  txMode = tx;
  flag = false;
  Serial.println(tx ? "Mode: TX" : "Mode: RX");
  if (!tx) startRx();
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  pinMode(PIN_BOOT, INPUT_PULLUP);
  Serial.println("ESP32 SMA test");

  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_NSS);
  int8_t pwr = TX_DBM > TX_DBM_MAX ? TX_DBM_MAX : TX_DBM;

  
  int16_t s = radio.begin(FREQ_MHZ, 812.5, 9, 7, RADIOLIB_SX128X_SYNC_WORD_PRIVATE, pwr);
  if (s != RADIOLIB_ERR_NONE) halt("radio.begin", s);

  // LDO mode
  uint8_t ldo = 0x00;
  s = mod->SPIwriteStream(0x96, &ldo, 1);
  if (s != RADIOLIB_ERR_NONE) halt("LDO mode", s);

  radio.setRfSwitchPins(RADIOLIB_NC, PIN_TXEN);
  radio.setDio1Action(onDio1);

  Serial.printf("OK: %.1f MHz, SX1280 %d dBm (~%d dBm after RFX2401C, unmeasured)\n", FREQ_MHZ, pwr, pwr + 25);
  setMode(false);
}

void loop() {
  static bool lastBtn = HIGH;
  bool btn = digitalRead(PIN_BOOT);
  if (lastBtn == HIGH && btn == LOW) { setMode(!txMode); delay(200); }
  lastBtn = btn;
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 't') setMode(true);
    if (c == 'r') setMode(false);
  }

  if (txMode) {
    static uint32_t last = 0;
    if (millis() - last >= 1000) {
      last = millis();
      String msg = "ping " + String(count++);
      int16_t t = radio.transmit(msg);
      Serial.printf("TX \"%s\" -> %s\n", msg.c_str(), t == RADIOLIB_ERR_NONE ? "ok" : String(t).c_str());
    }
  } else if (flag) {
    flag = false;
    String msg;
    int16_t r = radio.readData(msg);
    if (r == RADIOLIB_ERR_NONE) {
      Serial.printf("RX \"%s\"  RSSI %.1f dBm  SNR %.1f dB\n", msg.c_str(), radio.getRSSI(), radio.getSNR());
    } else if (r == RADIOLIB_ERR_CRC_MISMATCH) {
      Serial.println("RX CRC error");
    } else {
      Serial.printf("RX failed, code %d\n", r);
    }
    startRx();
  }
}
