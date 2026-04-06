# 📡 Puente Serial-BLE para ESP32

Este proyecto implementa un servidor **Bluetooth Low Energy (BLE)** en un ESP32 que actúa como un puente bidireccional (UART sobre BLE). El código simula el comportamiento de la librería clásica `BluetoothSerial`, permitiendo enviar y recibir mensajes entre el Monitor Serial de tu ordenador y un dispositivo móvil.

Esta aproximación es especialmente útil porque el BLE es compatible con dispositivos iOS (que no soportan el Bluetooth clásico SPP) y funciona en variantes modernas del ESP32 (como el ESP32-S3 o C3) que solo cuentan con tecnología BLE.

## 📌 Descripción General

El programa establece un servicio BLE estándar (tipo Nordic UART Service). Todo lo que escribas en el Monitor Serial del PC se enviará a tu móvil por Bluetooth, y todo lo que escribas en el móvil se imprimirá en la pantalla de tu ordenador.

## ⚙️ Configuración y Uso

Sigue estos pasos para probar la comunicación:

1. **Carga el código**: Compila y sube el proyecto a tu placa ESP32 usando PlatformIO.
2. **Abre el Monitor Serial**: Configura la velocidad a `115200` baudios. Verás el mensaje: *"The device started, now you can pair it with bluetooth!"*
3. **Prepara tu móvil**: 
   Descarga una aplicación de terminal BLE. Algunas opciones gratuitas y populares son:
   * **Android / iOS:** *nRF Connect for Mobile*, *LightBlue* o *Serial Bluetooth Terminal*.
4. **Conecta el dispositivo**:
   * Abre la app en tu móvil y escanea los dispositivos Bluetooth cercanos.
   * Busca y conéctate al dispositivo llamado **`ESP32test`**.
5. **Comunícate**:
   * **Desde el móvil al PC:** Busca la característica con permisos de escritura (WRITE) en la app, escribe un texto y envíalo. Aparecerá en el Monitor Serial de tu ordenador.
   * **Desde el PC al móvil:** Suscríbete a las notificaciones (NOTIFY) en la app de tu móvil. Luego, escribe algo en el Monitor Serial del PC y presiona *Enter*; el texto aparecerá en la pantalla de tu teléfono.

## 🧠 Estructura del Código

El código está dividido en dos partes principales:

* **Bloque Adaptador BLE:** Contiene funciones personalizadas (`bleBegin`, `bleAvailable`, `bleRead`, `bleWrite`) que configuran el servidor, el servicio y las características BLE (UUIDs). Este bloque envuelve la complejidad del BLE para que se use igual que un puerto Serial normal.
* **Bucle Principal (`loop`):** Escucha constantemente ambos canales. Si detecta datos en el cable USB (`Serial.available`), los manda por Bluetooth. Si detecta datos entrantes por Bluetooth (`bleAvailable`), los imprime por USB.

## 🛠️ Tecnologías y UUIDs

* **Framework:** Arduino (vía PlatformIO)
* **Librerías:** `<BLEDevice.h>`, `<BLEServer.h>`, `<BLE2902.h>`
* **Servicio UART UUID:** `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`
* **RX (Recepción) UUID:** `6E400002-B5A3-F393-E0A9-E50E24DCCA9E`
* **TX (Transmisión) UUID:** `6E400003-B5A3-F393-E0A9-E50E24DCCA9E`
