// Librerías necesarias para la comunicación SPI y el módulo nRF24L01
#include <SPI.h>          // Librería para comunicación SPI
#include <nRF24L01.h>     // Definiciones específicas del nRF24L01
#include <RF24.h>         // Librería principal para controlar el módulo

// Creación del objeto radio
// RF24(CE, CSN)
// CE conectado al pin 9
// CSN conectado al pin 10
RF24 radio(9, 10); 

// Dirección del canal de comunicación
// Debe ser EXACTAMENTE la misma que en el transmisor (TX)
const byte address[6] = "00001";

// Arreglo donde se almacenará el mensaje recibido
// El tamaño máximo que soporta el nRF24L01 es de 32 bytes
char dataReceived[32];

void setup() {

  // Inicializa la comunicación serial para monitorear los mensajes recibidos
  Serial.begin(9600);

  // Inicializa el módulo nRF24L01
  if (!radio.begin()) {
    // Si el módulo no responde, muestra error y detiene la ejecución
    Serial.println("nRF24L01 no responde!");
    while (1); // Bucle infinito para detener el programa
  }

  // Abre el canal de lectura en el pipe 1 con la dirección definida
  radio.openReadingPipe(1, address);

  // Configura el nivel de potencia de recepción/transmisión
  radio.setPALevel(RF24_PA_LOW);

  // Coloca el módulo en modo receptor
  radio.startListening(); 

  // Mensaje en la terminal indicando que el receptor está listo
  Serial.println("Receptor listo...");
}

void loop() {

  // Verifica si hay datos disponibles en el buffer
  if (radio.available()) {

    // Lee los datos recibidos y los guarda en el arreglo
    radio.read(&dataReceived, sizeof(dataReceived));

    // Muestra el mensaje recibido en la terminal
    Serial.print("Mensaje recibido: ");
    Serial.println(dataReceived);
  }
}