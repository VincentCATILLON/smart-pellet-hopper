#include "esp_ota_ops.h"
#include "src/config/ota.h"
#include <Arduino.h>
#include "src/config/config.h"
#include "src/sensors/simulated_sensor.h"
#include "src/sensors/vl53l5cx_sensor.h"
#include "src/processing/grid_processor.h"
#include "src/serializers/json_serializer.h"
#include "src/transports/zigbee/zigbee_transport.h"

SimulatedSensor simulatedSensor;
VL53L5CXSensor physicalSensor;
Sensor& sensor = config::SIMULATION_MODE ? static_cast<Sensor&>(simulatedSensor) : static_cast<Sensor&>(physicalSensor);
ZigbeeTransport zigbee;
Transport& transport = zigbee;

uint32_t lastReport = 0;
uint32_t sequence = 0;

void checkZigbeeReset(uint32_t now) {
    static bool pressed = false;
    static bool armed = false;
    static uint32_t started = 0;
    if (digitalRead(BOOT_PIN) == LOW) {
        if (!pressed) {
            pressed = true;
            started = now;
        }
        if (!armed && now - started >= 5000) {
            armed = true;
            Serial.println("Release BOOT to reset Zigbee");
        }
    } else {
        pressed = false;
        // Release before reboot so GPIO9 does not select download mode.
        if (armed) {
            armed = false;
            zigbee.resetNetwork();
        }
    }

    static char line[32];
    static size_t length = 0;
    while (Serial.available()) {
        const int c = Serial.read();
        if (c == '\n' || c == '\r') {
            if (length == sizeof("RESET_ZIGBEE") - 1 &&
                memcmp(line, "RESET_ZIGBEE", length) == 0 && !pressed) {
                zigbee.resetNetwork();
            }
            length = 0;
        } else if (length < sizeof(line)) {
            line[length++] = c;
        }
    }
}

// Defer Arduino's automatic confirmation until the new image passes a health check.
extern "C" bool verifyRollbackLater() { return true; }

bool pendingUpdate = false;
bool sensorStarted = false;
uint32_t lastSensorAttempt = 0;

void startSensor() {
    sensorStarted = sensor.begin();
    lastSensorAttempt = millis();
    Serial.println(sensorStarted ? "Sensor ready" : "Sensor unavailable, retrying in 30 seconds");
}

void setup() {
    pinMode(BOOT_PIN, INPUT_PULLUP);
    Serial.begin(115200);
    delay(2000);
    randomSeed(micros());
    esp_ota_img_states_t state;
    pendingUpdate = esp_ota_get_state_partition(esp_ota_get_running_partition(), &state) == ESP_OK &&
                    state == ESP_OTA_IMG_PENDING_VERIFY;
    Serial.printf("Zigbee OTA firmware %s (OTA %lu)\n", ota::VERSION, (unsigned long)ota::FILE_VERSION);
    Serial.println("Initializing Zigbee...");
    if (!transport.begin()) {
        Serial.println("Zigbee initialization failed");
        delay(3000);
        ESP.restart();
    }
    startSensor();
}

void loop() {
    const uint32_t now = millis();
    if (pendingUpdate) {
        if (sequence && zigbee.isConnected()) {
            if (esp_ota_mark_app_valid_cancel_rollback() == ESP_OK) {
                pendingUpdate = false;
                Serial.println("OTA firmware verified");
            }
        }
        if (pendingUpdate && now >= 120000) {
            Serial.println("OTA health check failed, rolling back");
            esp_ota_mark_app_invalid_rollback_and_reboot();
            ESP.restart();
        }
    }
    if (!pendingUpdate && zigbee.serviceOTA()) {
        delay(50);
        return;
    }
    checkZigbeeReset(now);
    if (!sensorStarted || now - (sequence ? lastReport : lastSensorAttempt) >= 30000) {
        if (now - lastSensorAttempt >= 30000) startSensor();
        if (!sensorStarted) { delay(10); return; }
    }
    if (now - lastReport < config::REPORT_INTERVAL_MS) {
        delay(10);
        return;
    }
    if (!sensor.isReady()) { delay(10); return; }
    lastReport = now;
    const auto raw = sensor.read();
    const auto frame = computeFrame(raw, ++sequence);
    printFrameJson(frame);
    transport.publish(frame);
}
