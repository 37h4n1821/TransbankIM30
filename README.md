# TransbankIM30 - Libreria Arduino / ESP32

![Terminal Transbank IM30 integrado con ESP32 en máquina de autoatención](docs/images/portada_im30.jpg)
*Terminal de autoatención Transbank IM30 operando con ESP32, pantalla LCD 20x4 y aro LED WS2812*

Esta libreria facilita la comunicacion serial entre un microcontrolador (como ESP32 o Arduino) y un terminal de autoatencion Transbank (homologado PAX IM30). Implementa el protocolo de Autoatencion con comandos de Venta, Inicializacion y Polling.

## Hardware Necesario

1. **Microcontrolador**: ESP32, Arduino Mega, o cualquier placa con al menos un puerto Serial por Hardware (HardwareSerial) disponible.
2. **Modulo Conversor TTL a RS232**: El protocolo Transbank utiliza RS232, por lo que los niveles logicos TTL del microcontrolador deben convertirse (ej. usando un chip MAX3232 o similar).
3. **Terminal Transbank IM30**: Configurado en modo Autoatencion a 115200 baudios (8N1).
4. **Cables de Conexion**: Para RX, TX, GND y VCC.

### Conexión Terminal IM30 (RJ45 RS232-A) ↔ Módulo MAX3232 (DB9)
![Conexión IM30 RS232-A a Módulo RS232 MAX3232](docs/images/conexion_im30_rs232.png)

### Conexión Módulo RS232 (MAX3232) ↔ ESP32 (UART2)
![Conexión Módulo RS232 MAX3232 a ESP32 DevKit](docs/images/conexion_rs232_esp32.png)

## Instalacion

1. Descarga este repositorio como archivo ZIP o clonalo.
2. En el Arduino IDE, ve a **Programa > Incluir Libreria > Añadir biblioteca .ZIP...**
3. Selecciona el archivo descargado o mueve la carpeta TransbankIM30 a tu directorio de libraries de Arduino.

## Ejemplo de Uso

Encontraras ejemplos completos en la carpeta examples/. Aqui hay un uso basico de inicializacion:

```cpp
#include <TransbankIM30.h>

// Usa el Serial2 del ESP32 (Pines RX=16, TX=17)
TransbankIM30 pos(Serial2);

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, 16, 17);
  
  pos.begin();
  
  if (pos.checkCommunication()) {
    Serial.println("POS Conectado.");
    pos.initializePOS();
  }
}

void loop() {
  // Ejemplo: Iniciar una venta de 500 pesos al recibir un evento
  // int result = pos.startSale(500, "TICKET001");
}
```

## Licencia
MIT
