#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLE2902.h>

// ====================================================================
// BLOQUE ADAPTADOR BLE (Simula el comportamiento de BluetoothSerial)
// ====================================================================
BLECharacteristic *pTxCharacteristic;
std::string rxBuffer = ""; // Memoria temporal para los datos que llegan

// Detecta cuando el móvil envía algo y lo guarda en el buffer
class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
        rxBuffer += pCharacteristic->getValue(); 
    }
};

// Inicializa el BLE (equivale a SerialBT.begin)
void bleBegin(String name) {
    BLEDevice::init(name.c_str());
    BLEServer *pServer = BLEDevice::createServer();
    BLEService *pService = pServer->createService("6E400001-B5A3-F393-E0A9-E50E24DCCA9E");
    
    pTxCharacteristic = pService->createCharacteristic("6E400003-B5A3-F393-E0A9-E50E24DCCA9E", BLECharacteristic::PROPERTY_NOTIFY);
    pTxCharacteristic->addDescriptor(new BLE2902());
    
    BLECharacteristic *pRxCharacteristic = pService->createCharacteristic("6E400002-B5A3-F393-E0A9-E50E24DCCA9E", BLECharacteristic::PROPERTY_WRITE);
    pRxCharacteristic->setCallbacks(new MyCallbacks());
    
    pService->start();
    pServer->getAdvertising()->start();
}

// Funciones equivalentes a las de SerialBT
bool bleAvailable() { return rxBuffer.length() > 0; }
char bleRead() { char c = rxBuffer[0]; rxBuffer.erase(0, 1); return c; }
void bleWrite(char c) { uint8_t val = c; pTxCharacteristic->setValue(&val, 1); pTxCharacteristic->notify(); }
// ====================================================================


// --- TU CÓDIGO ORIGINAL ADAPTADO ---

void setup() {
  Serial.begin(115200);
  bleBegin("ESP32test"); // Sustituye a SerialBT.begin()
  Serial.println("The device started, now you can pair it with bluetooth!");
}

void loop() {
  // Si escribes en el PC, se envía al móvil
  if (Serial.available()) {
    bleWrite(Serial.read());
  }
  
  // Si escribes en el móvil, se envía al PC
  if (bleAvailable()) {
    Serial.write(bleRead());
  }
  
  delay(20);
}