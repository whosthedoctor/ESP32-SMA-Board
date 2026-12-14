I am making this project in order to learn more about how ESP-32s work and how RF transmission is integrated into boards. I am making this as small as possible, but with the same dimensions and port I have right now, so all cases I have made previously will fit. It will be quite expensive, but its range will match it.

# Features

This project uses an ESP32-C3FH4 with 4 MB of built-in flash and no external antenna, uses USB-C, and has a power LED but no GPIO LED. It is a 2-layer board, using a 52MHz crystal for the SX1280 and a 40 MHZ crystal for the ESP. It has 3 extra GPIO pins, two for RX and TX but available for other use, and one for general use, so a total of five pins, 5v, GND, and the 3 GPIOs. It has both RST and BOOT buttons.

## Technical Specifications

Board

- Dimensions
  - 34x26 mm, 1mm rounded corners, 2-layer FR-4, 1.6mm
- JLCPCB Assembly
  - 46 parts placed (economic assembly, 5 boards). Pin header and SMA connectors hand-soldered. C3/C4/C9/C10 are unpopulated.
- Features
  - BOOT and RST buttons, red power LED, test pads for 3.3v, 5v, and GND.
  - 5 Pin header with 5v, GND, IO8, RX, and TX

MCU

- ESP32-C3FH4
  - RISC-V, 160 MHz, 4 MB flash, 40 MHZ crystal

 SX1280 + RFX2401C Radio

- 2.4-2.5 GHz band
- Modes
  - LoRa
  - FLRC
  - GFSK (fastest)
- 52 MHz crystal
- 50-ohm SMA connector
- Expectations
  - +20 dBm from amp
  - -130 dBm LoRa sensitivity
  - No idea on range, >1 km expected

Power

- 1 A max current draw, 5v in, 5.1k USB-C CC pull-downs.

Firmware Expectations

- SX1280 runs in LDO mode, no DC-DC inductor
- GPIO2 high = transmit, low = receive
- GPIO2 has a pull-up, so it is in default TX mode at boot
- RXEN is tied to 3.3v, front end never turns off.

# Pictures

Here are 3d renders from JLCPCB, as KiCad does not have 3d models for all:
![3D front](Images/3d-front.png)

![3D back](Images/3d-back.png)

Images from KiCad PCB routing pictures front:

![PCB front](Images/pcb-front-copper.png)

KiCad Back:

![PCB back](Images/pcb-back-copper.png)

and Schematic:
![Schematic](Images/schematic.png)

# BOM

| Part | Designator | Qty/board | Qty ordered | Unit (USD) | Line total (USD) | Vendor | Part # | Funding | Link |
|---|---|---|---|---|---|---|---|---|---|
| Walsin 0.8pF 50V NP0 0402 | C1 | 1 | 5 | 0.0174 | 0.09 | Walsin | C172853 |  | [link](https://jlcpcb.com/partdetail/1729-RF15N0R8A500/C172853) |
| Murata 1.2pF 50V C0G 0402 | C2, C28 | 2 | 10 | 0.0286 | 0.29 | Murata | C76899 |  | [link](https://jlcpcb.com/partdetail/1186-GJM1555C1H1R2WB01D/C76899) |
| Samsung 470nF 10V X5R 0402 | C5 | 1 | 5 | 0.0073 | 0.04 | Samsung | C47339 |  | [link](https://jlcpcb.com/partdetail/1877-CL05A474KP5NNNC/C47339) |
| Samsung 100nF 16V X7R 0402 | C6, C7, C8, C12, C13, C17, C21, C22, C24 | 9 | 45 | 0.0021 | 0.09 | Samsung | C1525 |  | [link](https://jlcpcb.com/partdetail/1877-CL05B104KO5NNNC/C1525) |
| Samsung 1uF 25V X5R 0402 | C11, C25 | 2 | 10 | 0.0047 | 0.05 | Samsung | C52923 |  | [link](https://jlcpcb.com/partdetail/1877-CL05A105KA5NQNC/C52923) |
| Samsung 10pF 50V C0G 0402 | C14, C15 | 2 | 10 | 0.0049 | 0.05 | Samsung | C32949 |  | [link](https://jlcpcb.com/partdetail/1877-CL05C100JB5NNNC/C32949) |
| Samsung 10uF 10V X5R 0603 | C16, C20, C23 | 3 | 15 | 0.0099 | 0.15 | Samsung | C19702 |  | [link](https://jlcpcb.com/partdetail/1877-CL10A106KP8NNNC/C19702) |
| Samsung 22uF 6.3V X5R 0603 | C18 | 1 | 5 | 0.0219 | 0.11 | Samsung | C59461 |  | [link](https://jlcpcb.com/partdetail/1877-CL10A226MQ8NRNC/C59461) |
| Samsung 10nF 50V X7R 0402 | C19 | 1 | 5 | 0.0028 | 0.01 | Samsung | C15195 |  | [link](https://jlcpcb.com/partdetail/1877-CL05B103KB5NNNC/C15195) |
| FH 100pF 50V C0G 0402 | C26, C29 | 2 | 10 | 0.0016 | 0.02 | FH | C1546 |  | [link](https://jlcpcb.com/partdetail/1003-0402CG101J500NT/C1546) |
| Walsin 0.5pF 50V NP0 0402 | C27 | 1 | 5 | 0.0026 | 0.01 | Walsin | C152789 |  | [link](https://jlcpcb.com/partdetail/1548-0402N0R5C500CT/C152789) |
| Murata 3.0nH 0402 inductor | L1 | 1 | 5 | 0.0252 | 0.13 | Murata | C19898 |  | [link](https://jlcpcb.com/partdetail/1186-LQG15HS3N0S02D/C19898) |
| Murata 2.5nH 0402 inductor | L2 | 1 | 5 | 0.0437 | 0.22 | Murata | C703121 |  | [link](https://jlcpcb.com/partdetail/MurataElectronics-LQW15AN2N5C00D/C703121) |
| Uni-Royal 10k 1% 0402 | R1, R6, R9, R10 | 4 | 20 | 0.0009 | 0.02 | Uni-Royal | C25744 |  | [link](https://jlcpcb.com/partdetail/1757-0402WGF1002TCE/C25744) |
| Uni-Royal 5.1k 1% 0402 | R4, R5 | 2 | 10 | 0.0008 | 0.01 | Uni-Royal | C25905 |  | [link](https://jlcpcb.com/partdetail/1757-0402WGF5101TCE/C25905) |
| Uni-Royal 22R 5% 0402 | R7, R8 | 2 | 10 | 0.0010 | 0.01 | Uni-Royal | C25092 |  | [link](https://jlcpcb.com/partdetail/1757-0402WGF220JTCE/C25092) |
| XKB tactile switch 5.1mm | SW1, SW2 | 2 | 10 | 0.0197 | 0.20 | XKB Connection | C318884 |  | [link](https://jlcpcb.com/partdetail/XKBConnection-TS-1187A-B-A-B/C318884) |
| HRO USB-C receptacle 16P | J4 | 1 | 5 | 0.1866 | 0.93 | HRO | C165948 |  | [link](https://jlcpcb.com/partdetail/KoreanHropartsElec-TYPE-C-31-M-12/C165948) |
| BOOMELE 1x5 2.54mm female header | J2 | 1 | 5 | 0.0930 | 0.46 | BOOMELE | C50950 |  | [link](https://jlcpcb.com/partdetail/BOOMELE-2.54-1*5P/C50950) |
| AMS1117-3.3 LDO | U4 | 1 | 5 | 0.2010 | 1.01 | AMS | C6186 |  | [link](https://jlcpcb.com/partdetail/AMS-AMS1117-3.3/C6186) |
| Espressif ESP32-C3FH4 | U1 | 1 | 5 | 2.1878 | 10.94 | Espressif | C2858491 |  | [link](https://jlcpcb.com/partdetail/EspressifSystems-ESP32-C3FH4/C2858491) |
| Semtech SX1280 | U2 | 1 | 5 | 4.6043 | 23.02 | Semtech | C125969 |  | [link](https://jlcpcb.com/partdetail/SEMTECH-SX1280IMLTRT/C125969) |
| Skyworks RFX2401C | U3 | 1 | 5 | 0.9624 | 4.81 | Skyworks | C19213 |  | [link](https://jlcpcb.com/partdetail/SkyworksSolutionsInc-RFX2401C/C19213) |
| HD 52MHz crystal 2016 | Y1 | 1 | 5 | 0.1428 | 0.71 | HD | C781783 |  | [link](https://jlcpcb.com/parts/componentSearch?searchTxt=C781783) |
| Murata 40MHz crystal 8pF 2016 | Y3 | 1 | 5 | 0.2667 | 1.33 | Murata | C1870451 |  | [link](https://jlcpcb.com/partdetail/MurataElectronics-XRCGB40M000F1S1BR0/C1870451) |
| SMA female edge-mount connector | J3 | 1 | 10 | 0.00 | 0.00 | Superbat | B09V5811S7 | Already owned | [link](https://www.amazon.com/dp/B09V5811S7) |
| 2.4GHz antenna, SMA male | ANT1 | 2 | 4 | 6.68 | 13.36 | BOOBRIE | B0991PKTDL |  | [link](https://www.amazon.com/BOOBRIE-Antenna-802-11b-Aerial-Wireless/dp/B0991PKTDL) |
| KENTO red LED 0603 | D1 | 1 | 5 | 0.00 | 0.00 | Hubei KENTO | C2286 |  | [link](https://jlcpcb.com/parts/componentSearch?searchTxt=C2286) |
| Uni-Royal 1k 1% 0402 | R2 | 1 | 5 | 0.00 | 0.00 | Uni-Royal | C11702 |  | [link](https://jlcpcb.com/parts/componentSearch?searchTxt=C11702) |
| JLC component order difference |  | 1 |  | 1.56 | 1.56 | JLCPCB |  |  | [link](https://cart.jlcpcb.com/) |
| PCB fabrication, 5 boards |  | 1 |  | 4.00 | 4.00 | JLCPCB |  |  | [link](https://jlcpcb.com/capabilities/pcb-capabilities) |
| PCBA setup fee |  | 1 |  | 8.24 | 8.24 | JLCPCB |  |  | [link](https://jlcpcb.com/pcb-assembly) |
| PCBA stencil |  | 1 |  | 1.55 | 1.55 | JLCPCB |  |  | [link](https://jlcpcb.com/pcb-assembly) |
| Extended part fees |  | 1 |  | 33.99 | 33.99 | JLCPCB |  |  | [link](https://jlcpcb.com/pcb-assembly) |
| SMT assembly |  | 1 |  | 1.84 | 1.84 | JLCPCB |  |  | [link](https://jlcpcb.com/pcb-assembly) |
| Nitrogen reflow |  | 1 |  | 0.91 | 0.91 | JLCPCB |  |  | [link](https://jlcpcb.com/pcb-assembly) |
| Shipping, UPS Express Saver |  | 1 |  | 28.04 | 28.04 | JLCPCB |  |  | [link](https://jlcpcb.com/) |
| **Total** | | | | | **138.20** | | | | |

Total excludes estimated import duties/taxes and payment fees.

# Test Firmware

```cpp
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
```

Assuming this works, there's another script in /Firmware that converts UART RX and TX pins to transmission, or receiving.

## Reviewer Notes

Any DRC issues are chalked up to silkscreen warnings, which are cut off at JLCPCB regardless.

Any ERC issues are entirely inconsequential; missing a simple power flag will not cause the board to malfunction.

Assembly is chosen instead of a stencil as I do not have the facilities or products to manufacture in-house.

The reason it took so little time was that most of the parts and ideas were suggested by a previous Fabricate project, where a reviewer decided that these parts were mainly a breakout, so I have integrated them into a microcontroller for this project. Also, FreeRoute was used in order to reduce design time, and the lapse was cut significantly (not including FreeRoute work time). 
