#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEClient.h>

#include <HardwareSerial.h>
#include <string.h>

static BLEAdvertisedDevice* foundDevice = nullptr;

#define CHECK_TIME 5
#define TARGET_NAME "abcd"
#define SERVICE_UUID "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"

ulong lastScan = -1;
BLEClient* pClient = nullptr;
BLERemoteCharacteristic* pRemoteCharacteristic = nullptr;

class DeviceCallbacks : public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice device) override {
    if (device.getName() == TARGET_NAME) {
      foundDevice = new BLEAdvertisedDevice(device);
      BLEDevice::getScan()->stop();
    }
  }
};


void initBLE() {
    BLEDevice::init("Twingo mod car B)");
}

bool connectToServer() {
    if (!foundDevice) return false;

    Serial.println("Connecting to device...");
    pClient = BLEDevice::createClient();
    if (!pClient->connect(foundDevice)) {
        Serial.println("Failed to connect!");
        return false;
    }

    Serial.println("Connected. Looking for service...");
    BLERemoteService* pRemoteService = nullptr;
    try {
        pRemoteService = pClient->getService(SERVICE_UUID);
    } catch (...) {
        Serial.println("Service not found!");
        pClient->disconnect();
        return false;
    }

    pRemoteCharacteristic = pRemoteService->getCharacteristic(CHARACTERISTIC_UUID);
    if (!pRemoteCharacteristic) {
        Serial.println("Characteristic not found!");
        pClient->disconnect();
        return false;
    }

    Serial.println("Characteristic found. Ready to read/write.");
    return true;
}

void loopBLE() {
    ulong now = millis();
    
    if(foundDevice == nullptr && now-lastScan >= CHECK_TIME * 2000) {
        lastScan = now;

        BLEScan* scan = BLEDevice::getScan();
        scan->setAdvertisedDeviceCallbacks(new DeviceCallbacks());
        scan->setActiveScan(true);
        scan->start(CHECK_TIME);
    }

    if (foundDevice && pRemoteCharacteristic == nullptr) {
        if (connectToServer()) {

            // std::string data = "Hello BLE";
            // pRemoteCharacteristic->writeValue(data);
            // Serial.println("Data written to characteristic.");

            // std::string received = pRemoteCharacteristic->readValue();
            // Serial.print("Received: ");
            // Serial.println(received.c_str());
        }
    }
}