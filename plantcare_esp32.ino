
#include <WiFi.h>

#define SOIL_PIN 34

// Enter your Wi-Fi details
const char* WIFI_NAME = "vivo Y29 5G";
const char* WIFI_PASSWORD = "Vixky123";

void setup() {
    Serial.begin(115200);
    pinMode(SOIL_PIN, INPUT);

    Serial.println("PlantCare ESP32 Starting...");

    WiFi.begin(vivo Y29 5G, Vixky123);

    Serial.print("Connecting to Wi-Fi");

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("Wi-Fi Connected!");
    Serial.println(WiFi.localIP());
}

void loop() {
    int soilValue = analogRead(SOIL_PIN);

    Serial.print("Soil Moisture Raw Value: ");
    Serial.println(soilValue);

    if (soilValue < 2500) {
        Serial.println("Soil Status: WET");
    } else {
        Serial.println("Soil Status: DRY");
    }

    Serial.println("-------------------------");

    delay(1000);
}
