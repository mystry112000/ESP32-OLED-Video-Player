#include "FS.h"
#include "SPIFFS.h"
#include <Adafruit_GFX.h>
#include <SH1106.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define I2C_SDA 21
#define I2C_SCL 22
#define OLED_ADDRESS 0x3C

SH1106 display;

#define TARGET_FPS 30
#define FRAME_DELAY_MS (1000 / TARGET_FPS)

#define FRAME_WIDTH 128
#define FRAME_HEIGHT 64
#define BYTES_PER_FRAME (FRAME_WIDTH * FRAME_HEIGHT / 8)

File videoFile;
uint32_t totalFrames = 0;
uint32_t currentFrame = 0;

void setup() {
    Serial.begin(115200);
    delay(100);

    Serial.println("\n\n=== ESP32 Video Player ===");

    Wire.begin(I2C_SDA, I2C_SCL);

    Serial.println("Initializing display...");
    display.begin();

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0, 0);
    display.println("Initializing...");
    display.display();

    Serial.println("Mounting SPIFFS...");
    if (!SPIFFS.begin(true)) {
        Serial.println("SPIFFS mount failed");
        display.clearDisplay();
        display.setCursor(0, 0);
        display.println("SPIFFS mount failed!");
        display.display();
        while (1);
    }

    File root = SPIFFS.open("/");
    File file = root.openNextFile();
    Serial.println("\nFiles in SPIFFS:");
    while (file) {
        Serial.print("  ");
        Serial.print(file.name());
        Serial.print(" - ");
        Serial.print(file.size());
        Serial.println(" bytes");
        file = root.openNextFile();
    }

    Serial.println("\nOpening video file...");
    videoFile = SPIFFS.open("/video.bin", "r");
    if (!videoFile) {
        Serial.println("Failed to open /video.bin");
        display.clearDisplay();
        display.setCursor(0, 0);
        display.println("video.bin not found!");
        display.display();
        while (1);
    }

    uint32_t fileSize = videoFile.size();
    totalFrames = fileSize / BYTES_PER_FRAME;

    Serial.println("\n=== Video Info ===");
    Serial.print("File size: ");
    Serial.print(fileSize);
    Serial.println(" bytes");
    Serial.print("Total frames: ");
    Serial.println(totalFrames);
    Serial.print("Duration: ");
    Serial.print(totalFrames / (float)TARGET_FPS);
    Serial.println(" seconds");

    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("Video ready!");
    display.setCursor(0, 10);
    display.print("Frames: ");
    display.println(totalFrames);
    display.setCursor(0, 20);
    display.print("Size: ");
    display.print(fileSize / 1024);
    display.println(" KB");
    display.display();

    delay(2000);

    Serial.println("\nStarting playback...");
}

void displayFrame(uint8_t* frameData) {
    display.clearDisplay();

    for (uint16_t i = 0; i < BYTES_PER_FRAME; i++) {
        uint8_t byte = frameData[i];
        uint16_t x = (i % (FRAME_WIDTH / 8)) * 8;
        uint16_t y = i / (FRAME_WIDTH / 8);

        for (int bit = 7; bit >= 0; bit--) {
            if (byte & (1 << bit)) {
                display.drawPixel(x + (7 - bit), y, WHITE);
            }
        }
    }

    display.display();
}

void loop() {
    static uint32_t lastFrameTime = 0;
    uint32_t currentTime = millis();

    if (currentTime - lastFrameTime < FRAME_DELAY_MS) {
        return;
    }

    lastFrameTime = currentTime;

    static uint8_t frameBuffer[BYTES_PER_FRAME];

    if (videoFile.available() >= BYTES_PER_FRAME) {
        int bytesRead = videoFile.read(frameBuffer, BYTES_PER_FRAME);

        if (bytesRead == BYTES_PER_FRAME) {
            displayFrame(frameBuffer);

            currentFrame++;

            if (currentFrame % 30 == 0) {
                Serial.print("Frame ");
                Serial.print(currentFrame);
                Serial.print("/");
                Serial.print(totalFrames);
                Serial.print(" (");
                Serial.print((currentFrame * 100) / totalFrames);
                Serial.println("%)");
            }
        }
    } else {
        Serial.println("\nEnd of video - looping...");

        videoFile.seek(0);
        currentFrame = 0;

        display.clearDisplay();
        display.setCursor(0, 0);
        display.println("Video looping...");
        display.display();
        delay(2000);
    }
}
