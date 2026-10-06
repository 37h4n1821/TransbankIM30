# TransbankIM30 - Libreria Arduino / ESP32

![Foto de portada de la libreria / terminal IM30](URL_FOTO_PORTADA)
*Espacio para la foto del POS Transbank IM30 o la placa funcionando*

Esta libreria facilita la comunicacion serial entre un microcontrolador (como ESP32 o Arduino) y un terminal de autoatencion Transbank (homologado PAX IM30). Implementa el protocolo de Autoatencion con comandos de Venta, Inicializacion y Polling.

## Hardware Necesario

1. **Microcontrolador**: ESP32, Arduino Mega, o cualquier placa con al menos un puerto Serial por Hardware (HardwareSerial) disponible.
2. **Modulo Conversor TTL a RS232**: El protocolo Transbank utiliza RS232, por lo que los niveles logicos TTL del microcontrolador deben convertirse (ej. usando un chip MAX3232 o similar).
3. **Terminal Transbank IM30**: Configurado en modo Autoatencion a 115200 baudios (8N1).
4. **Cables de Conexion**: Para RX, TX, GND y VCC.

![Diagrama de conexion](URL_FOTO_CONEXIONES)
*Espacio para foto o diagrama de conexion: Microcontrolador <--> Conversor RS232 <--> Terminal IM30*

## Instalacion

1. Descarga este repositorio como archivo ZIP o clonalo.
2. En el Arduino IDE, ve a **Programa > Incluir Libreria > Añadir biblioteca .ZIP...**
3. Selecciona el archivo descargado o mueve la carpeta TransbankIM30 a tu directorio de libraries de Arduino.

## Ejemplo de Uso

Encontraras ejemplos completos en la carpeta examples/. Aqui hay un uso basico de inicializacion:

`cpp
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
  // Ejemplo: Iniciar una venta de  pesos al recibir un evento
  // int result = pos.startSale(500, "TICKET001");
}
`

## Licencia
MIT
