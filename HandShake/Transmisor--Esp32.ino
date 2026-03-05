// Librerías necesarias para la comunicación SPI y el módulo nRF24L01
#include <SPI.h>          // Librería para comunicación SPI
#include <nRF24L01.h>     // Definiciones específicas del nRF24L01
#include <RF24.h>         // Librería principal para controlar el módulo

// Creación del objeto radio
// RF24(CE, CSN)
// CE conectado al pin 4
// CSN conectado al pin 5
RF24 radio(4, 5); 

// Dirección del canal de comunicación (debe ser la misma en el RX)
const byte address[6] = "00001";

// Mensaje que se enviará al receptor
char text[] = "Conexion OK";

void setup() {
  
  // Inicializa la comunicación serial para monitoreo
  Serial.begin(9600);

  // Inicializa el módulo nRF24L01
  if (!radio.begin()) {
    // Si el módulo no responde, muestra error y detiene el programa
    Serial.println("nRF24L01 no responde!");
    while (1); // Bucle infinito para detener ejecución
  }

  // Configura el canal de escritura con la dirección definida
  radio.openWritingPipe(address);

  // Configura el nivel de potencia de transmisión
  radio.setPALevel(RF24_PA_LOW); 

  // Coloca el módulo en modo transmisor
  radio.stopListening();
}

void loop() {

  // Envía el mensaje al dispositivo receptor
  radio.write(&text, sizeof(text));

  // Muestra en la terminal el mensaje enviado
  Serial.println("Mensaje enviado: " + String(text));

  // Espera 1 segundo antes de volver a enviar
  delay(1000); 
}