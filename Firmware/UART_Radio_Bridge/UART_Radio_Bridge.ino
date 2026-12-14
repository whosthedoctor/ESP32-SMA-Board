//UART to radio bridge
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

#define PIN_UART_RX 20
#define PIN_UART_TX 21
#define UART_BAUD 115200

#define FREQ_MHZ 2440.0
#define TX_DBM -5
#define TX_DBM_MAX 0

#define MAX_PACKET 255
#define GAP_MS 5

Module* mod = new Module(PIN_NSS, PIN_DIO1, PIN_NRST, PIN_BUSY, SPI);
SX1280 radio(mod);

volatile bool flag = false;
uint8_t buf[MAX_PACKET];
size_t len = 0;
uint32_t lastByte = 0;

void IRAM_ATTR onDio1() { flag = true; }

void halt(const char* what, int16_t s) {
  while (true) { Serial.printf("%s failed, code %d\n", what, s); delay(2000); }
}

void startRx() {
  int16_t s = radio.startReceive();
  if (s != RADIOLIB_ERR_NONE) Serial.printf("startReceive failed, code %d\n", s);
}

void sendBuf() {
  int16_t t = radio.transmit(buf, len);
  if (t != RADIOLIB_ERR_NONE) Serial.printf("TX failed, code %d\n", t);
  len = 0;
  flag = false;
  startRx();
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(UART_BAUD, SERIAL_8N1, PIN_UART_RX, PIN_UART_TX);
  delay(1500);
  Serial.println("ESP32 SMA UART bridge");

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

  Serial.printf("OK: %.1f MHz, UART %d baud on RX %d / TX %d\n", FREQ_MHZ, UART_BAUD, PIN_UART_RX, PIN_UART_TX);
  startRx();
}

void loop() {
  // UART in -> radio out
  while (Serial1.available() && len < MAX_PACKET) {
    buf[len++] = Serial1.read();
    lastByte = millis();
  }
  if (len == MAX_PACKET || (len > 0 && millis() - lastByte >= GAP_MS)) sendBuf();

  // radio in -> UART out
  if (flag) {
    flag = false;
    size_t n = radio.getPacketLength();
    uint8_t in[MAX_PACKET];
    int16_t r = radio.readData(in, n);
    if (r == RADIOLIB_ERR_NONE) {
      Serial1.write(in, n);
    } else if (r == RADIOLIB_ERR_CRC_MISMATCH) {
      Serial.println("RX CRC error");
    } else {
      Serial.printf("RX failed, code %d\n", r);
    }
    startRx();
  }
}
