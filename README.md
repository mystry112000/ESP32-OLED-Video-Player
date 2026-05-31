<h1 align="center">ESP32 OLED Video Player</h1>

<p align="center">
  <b>Play any black & white video on a 128x64 OLED display using ESP32</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/ESP32-NodeMCU--32S-blue?logo=espressif"/>
  <img src="https://img.shields.io/badge/OLED-SH1106_128x64-orange"/>
  <img src="https://img.shields.io/badge/I2C-SDA21_SCL22-yellow"/>
  <img src="https://img.shields.io/badge/arduino--cli-ready-green"/>
  <img src="https://img.shields.io/badge/license-MIT-white"/>
</p>

---

## Overview

Convert any video into **1-bit monochrome frames** and play them smoothly on a **128x64 OLED display** at **30 FPS** using ESP32.

The video is stored in **SPIFFS** (the ESP32's flash filesystem) and streamed frame-by-frame to the OLED.

---

## Hardware Requirements

| Component | Specification |
|-----------|---------------|
| ESP32 Board | NodeMCU-32S (or any ESP32) |
| OLED Display | SH1106 128x64, I2C |
| Wires | 4x female-to-female jumpers |

## Wiring

```
┌─────────┐          ┌──────────┐
│  ESP32  │          │  OLED    │
│         │          │          │
│  3.3V   ├──────────►  VCC     │
│         │          │          │
│  GND    ├──────────►  GND     │
│         │          │          │
│ GPIO21  ├──────────►  SDA     │
│         │          │          │
│ GPIO22  ├──────────►  SCL     │
└─────────┘          └──────────┘
```

---

## Software Setup

### 1. Install arduino-cli

```bash
# Windows
choco install arduino-cli

# macOS
brew install arduino-cli

# Linux
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh
```

### 2. Install ESP32 core & libraries

```bash
arduino-cli core update-index
arduino-cli core install esp32:esp32

arduino-cli lib install "Adafruit GFX Library"
arduino-cli lib install "SH1106"
```

### 3. Install Python dependencies

```bash
pip install -r requirements.txt
```

---

## Usage

### Step 1: Convert your video

Place your MP4 in `videos/` folder, then:

```bash
python compress.py
```

This creates `data/video.bin` (1024 bytes per frame at 128x64).

> **Pro tip:** High-contrast black & white videos look best on a monochrome OLED.

### Step 2: Upload the sketch

Put ESP32 into **download mode**:
- Connect **P0 (GPIO0)** → **GND**
- Press **EN** button

```bash
arduino-cli compile --fqbn esp32:esp32:esp32 .
arduino-cli upload -p COM_PORT --fqbn esp32:esp32:esp32 .
```

### Step 3: Upload video to SPIFFS

```bash
mkspiffs -c data -b 4096 -p 256 -s 0x160000 spiffs_image.bin
esptool --chip esp32 --port COM_PORT --baud 921600 write_flash -z 0x290000 spiffs_image.bin
```

### Step 4: Run!

1. **Remove** P0→GND jumper
2. Press **EN**
3. Watch your video on the OLED!

---

## Project Structure

```
├── oled_test.ino      # Main Arduino sketch
├── compress.py        # Video to 1-bit converter
├── requirements.txt   # Python deps
├── data/
│   └── video.bin      # Converted video (329 frames)
├── videos/            # Put your source videos here
└── README.md
```

---

## How It Works

1. **compress.py** reads each video frame, converts to grayscale, resizes to 128x64, and thresholds to 1-bit (black/white). Each pixel = 1 bit, packed 8 per byte (1024 bytes/frame).

2. The binary is stored in **SPIFFS** on the ESP32's flash.

3. The ESP32 reads frames from SPIFFS, renders pixel-by-pixel to the OLED, and loops at **30 FPS**.

---

## Troubleshooting

| Problem | Fix |
|---------|-----|
| Can't connect to ESP32 | Put P0→GND, press EN for download mode |
| SPIFFS mount failed | First boot auto-formats with `SPIFFS.begin(true)` |
| Video looks noisy | Use high-contrast source, avoid small text |
| Wrong boot mode error | Remove P0→GND after upload, press EN |

---

## Credits

- [ESP32_BadApple](https://github.com/hackffm/ESP32_BadApple) by Hackerspace-FFM
- [ESP32_Video_Display](https://github.com/younes-makhchan/ESP32_Video_Display) by younes-makhchan
- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
- [SH1106 Library](https://github.com/jakiki6/SH1106)

---

<p align="center">
  Made with ❤️ for the ESP32 & OLED community
</p>
