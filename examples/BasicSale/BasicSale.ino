#include <Arduino.h>
#include <TransbankIM30.h>

// Inicializar el POS usando Serial2 en un ESP32
// RX = GPIO 16, TX = GPIO 17
TransbankIM30 pos(Serial2);

void setup() {
  Serial.begin(115200);
  
  // Iniciar puerto serial para el POS
  Serial2.begin(115200, SERIAL_8N1, 16, 17);

  // Inicializar la clase
  pos.begin();

  Serial.println("Comprobando comunicacion con el POS...");
  
  // Polling (0100)
  if (pos.checkCommunication()) {
    Serial.println("Comunicacion OK. Inicializando POS...");
    
    // Comando Inicializacion (0070)
    if (pos.initializePOS()) {
      Serial.println("POS Inicializado correctamente.");
      
      // Iniciar una venta de prueba de $150
      Serial.println("Iniciando venta de $150...");
      int result = pos.startSale(150, "TEST0001");
      
      if (result == 0) {
        Serial.println("Venta aprobada!");
      } else {
        Serial.println("Venta rechazada o error en la comunicacion.");
      }
    } else {
      Serial.println("Error al inicializar el POS.");
    }
  } else {
    Serial.println("No hay respuesta del POS. Revisa las conexiones y el cable RS232.");
  }
}

void loop() {
  // El codigo de venta normalmente va aqui impulsado por botones o eventos
  delay(100);
}
