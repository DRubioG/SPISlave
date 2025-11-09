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
