# SPI_Slave
This repositor has the library to implement an Slave SPI device.

This library was created with internal interrupts of the microcontroller and compatible with Arduino IDE libraries.
It could be used in Arduino IDE or PlatformIO.

Because this library was created by raw, it has the following limits:
- Maximum SPI frequency: 300000Hz
- Minimum delay between messages: 10 ms

But this library it is not necessary to use the specific SPI pins. You can use whatever digital pins you want.

NOTE: It is created for a SPI MODE 0.

## Example

Example of the using of the library.

``` c++
#include "SPISlave.h"

#define CS    15
#define MOSI  2
#define MISO  4
#define SCK   16

#define SPI_SIZE 8


// SPISlave instantation
SPISlave spiSlave(CS, MOSI, MISO, SCK);  // CS, MOSI, MISO, SCK

uint8_t master_data = 0; // received data from master
uint8_t slv_data = 0; // send data to master

// Callback function. This function sends the incremental value from 0 to 255.
void testFunc() {
  slv_data = slv_data+1;
  spiSlave.setData(slv_data);
  Serial.print("Next data loaded: ");
  Serial.println(slv_data); // Print the next value that the master will read.

  Serial.print("Data received:  ");
  master_data = spiSlave.getData();
  Serial.println(master_data, HEX);  // Print the received data
}

void setup() {
  // Comms begin
  Serial.begin(115200);
  delay(1000); // Delay to start the serial.

  // Set the data size
  spiSlave.setSpiSize(SPI_SIZE);

  // Set the function that is going to be executed when the data is received.
  spiSlave.callback(testFunc);

  // Set the first data to be read.
  spiSlave.setData(slv_data); 

  // Start the slave.
  spiSlave.begin();

  // Start SPI slave
  Serial.println("SPI Slave started.");
}

void loop() {
}

```

- ***Master***: you can use a normal SPI master.

``` c++

#include <SPI.h>

const int pinCS = 5;  // Pin de selección de chip (Chip Select)

void setup() {
  // Configuración de la comunicación SPI
  Serial.begin(115200);  // Para monitorizar la comunicación en el puerto serie

  // Configura los pines SPI
  pinMode(pinCS, OUTPUT);
  digitalWrite(pinCS, HIGH); // Desactivar CS

  // Iniciar SPI como maestro
  SPI.begin();

  // Configuración de SPI a 300 kHz
  SPI.beginTransaction(SPISettings(300000, MSBFIRST, SPI_MODE0));

  Serial.println("SPI maestro iniciado a 300 kHz.");
}

void loop() {
  digitalWrite(pinCS, LOW);  // Activar chip select (CS)
  
  // Enviar un byte al esclavo
  byte dataToSend = 0x42; // Un valor de ejemplo
  byte receivedData = SPI.transfer(dataToSend);

  Serial.print("Dato enviado: ");
  Serial.println(dataToSend, HEX);
  Serial.print("Dato recibido: ");
  Serial.println(receivedData, HEX);

  digitalWrite(pinCS, HIGH);  // Desactivar chip select

  delay(1000); // Espera 1 segundo antes de enviar el siguiente dato
}


```