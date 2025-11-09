/**
 * @file SPISlave.h
 * @author Soceame (soceame@gmail.com)
 * @version 1.0
 * @date 2025-11-09
 * 
 */
#ifndef SPISLAVE_H
#define SPISLAVE_H

#include <Arduino.h>

/**
 * @brief This is the pointer to the propietary function.
 * 
 */
typedef void (*Function)();

/**
 * @class This is the definition of the SPI Slave class.
 * 
 * This class implements the Slave SPI protocol by interruptions.
 * This class is predefined to work with 8 bits, but this parameter could
 * change.
 * 
 * @note The maximum frequency of the SPI master is 300000 Hz.
 * @note The minimum delay between messages from the master is 10ms.
 * 
 */
class SPISlave {
	private:
/**
 * @brief This is the instantation of the input/output pin as properties.
 * 
 */
		int _pinCS = 0;
		int _pin_mosi = 0;
		int _pin_miso = 0;
		int _pin_sck = 0;
		
/**
 * @brief Properties with the values to send and received.
 * 
 */
		volatile uint8_t _rx_data = 0;    // Received data 
		volatile uint8_t _tx_data = 0;    // Send data

/**
 * @brief This is the index of the read values.
 * 
 */
		volatile uint8_t _bit_index = 0;  

/**
 * @brief This is the flag that indicates if the CS is down to do the reading or
 * writing.
 * 
 */
		volatile bool _cs_active = false;   
		
/**
 * @brief This is the predefined size of the SPI.
 * 
 */
		volatile int _size = 8;

/**
 * @brief This property references the propietary function that is going to be 
 * called.
 * 
 */
		volatile Function _function = nullptr;

/**
 * @brief This is the static pointer to the SPISlave instance.
 * 
 */
		static SPISlave* instance_; 



	public:
/**
 * @brief Construct a new spi slave object.
 * 
 * This method assigns the pin of the the pinout.
 * 
 * @code 
 * 
 * #include "SPISlave.h"
 * 
 * #define CS    15
 * #define MOSI  2
 * #define MISO  4
 * #define SCK   16
 * 
 * SPISlave spiSlave(CS, MOSI, MISO, SCK);  // CS, MOSI, MISO, SCK
 * 
 * @endcode
 * 
 * 
 * @param pinCS This is the CS SPI pin (Chip Select)
 * @param pinMOSI This is the MOSI SPI pin (Master Output-Slave Input)
 * @param pinMISO This is the MISO pin (Master Input-Slave Output)
 * @param pinSCK This is the SCK pin (SPI Clock)
 */
		SPISlave(int pinCS, int pinMOSI, int pinMISO, int pinSCK);

/**
 * @brief This method configures all the internal paremeters of the class.
 * 
 * @code 
 * 
 * 
 * #include "SPISlave.h"
 * 
 * #define CS    15
 * #define MOSI  2
 * #define MISO  4
 * #define SCK   16
 * 
 * SPISlave spiSlave(CS, MOSI, MISO, SCK);  // CS, MOSI, MISO, SCK
 * 
 * spiSlave.begin();
 * 
 * @endcode
 * 
 */
		void begin();

/**
 * @brief This method is the callback of the SPI CS pin.
 * 
 * If a falling edge is detected in CS pin, this method is called. This callback
 * initializes the transaction.
 * 
 */
		static void csInterrupt();

/**
 * @brief This method is the callback of the SPI SCK pin.
 * 
 * This method is called when a rising edge is detected in SCK pin. But only
 * transmit or receive data if the CS port was down previously.
 * 
 */
		static void sckInterrupt();

/**
 * @brief Set the Instance object.
 * 
 * @param instance Instance that is going to be used.
 */
		static void setInstance(SPISlave* instance);

/**
 * @brief Get the Data object.
 * 
 * This method returns the 8 bits read by the SPI.
 * 
 * @code 
 * 
 * 
 * #include "SPISlave.h"
 * 
 * #define CS    15
 * #define MOSI  2
 * #define MISO  4
 * #define SCK   16
 * 
 * SPISlave spiSlave(CS, MOSI, MISO, SCK);  // CS, MOSI, MISO, SCK
 * 
 * ...
 * spiSlave.begin();
 * spiSlave.callback(SPISlaveCallback); // Configure the callback function.
 * ...
 * 
 * uint8_t master_data = 0;
 * 
 * void SPISlaveCallback(){
 * 		master_data = spiSlave.getData();	// Data from the Master 
 * 
 * }
 * 
 * @endcode
 * 
 * 
 * @return uint8_t Value read using SPI.
 */
		uint8_t getData();

/**
 * @brief Set the Spi Size object.
 * 
 * @code 
 * 
 * #include "SPISlave.h"
 * 
 * #define CS    15
 * #define MOSI  2
 * #define MISO  4
 * #define SCK   16
 * 
 * #define SPI_SIZE 8
 * 
 * SPISlave spiSlave(CS, MOSI, MISO, SCK);  // CS, MOSI, MISO, SCK
 * 
 * ...
 * spiSlave.begin();
 * spiSlave.setSpiSize(SPI_SIZE);
 * ...
 * 
 * @endcode
 * 
 * @param size Size of the communication in bits.
 */
		void setSpiSize(int size);

/**
 * @brief Get the Spi Size object.
 * 
 * @return int Value of the size of the SPI.
 */
		int getSpiSize();

/**
 * @brief Set the Data object.
 * 
 * This method sets the data that is going to be returned to the master in the 
 * next reading of the master. The returned data is an 8 bit data.
 * 
 * @code 
 * 
 * #include "SPISlave.h"
 * 
 * #define CS    15
 * #define MOSI  2
 * #define MISO  4
 * #define SCK   16
 * 
 * SPISlave spiSlave(CS, MOSI, MISO, SCK);  // CS, MOSI, MISO, SCK
 * 
 * ...
 * spiSlave.begin();
 * spiSlave.setData(0);	// Load a 0 to master read at the beginning.
 * spiSlave.callback(SPISlaveCallback); // Configure the callback function.
 * ...
 * 
 * uint8_t master_data = 0;
 * uint8_t slave_data = 0;
 * 
 * void SPISlaveCallback(){
 * 		master_data = spiSlave.getData();	// Data from the Master 
 * 
 * 		slave_data = master_data+1;
 * 		spiSlave.setData(slave_data); // Load the new value that the master will read.
 * }
 * 
 * @endcode
 * 
 * @param data Value returned.
 */
		void setData(uint8_t data);

/**
 * @brief This method allows to call a propietary function when the SPI finish
 * a transanction.
 * 
 * @code 
 * 
 * #include "SPISlave.h"
 * 
 * #define CS    15
 * #define MOSI  2
 * #define MISO  4
 * #define SCK   16
 * 
 * SPISlave spiSlave(CS, MOSI, MISO, SCK);  // CS, MOSI, MISO, SCK
 * 
 * ...
 * spiSlave.begin();
 * spiSlave.setData(0);	// Load a 0 to master read at the beginning.
 * spiSlave.callback(SPISlaveCallback); // Configure the callback function.
 * ...
 * 
 * uint8_t master_data = 0;
 * uint8_t slave_data = 0;
 * 
 * void SPISlaveCallback(){
 * 		master_data = spiSlave.getData();	// Data from the Master 
 * 
 * 		slave_data = master_data+1;
 * 		spiSlave.setData(slave_data); // Load the new value that the master will read.
 * }
 * 
 * @endcode
 * 
 * @param function Function called. 
 */
		void callback(Function function);

};

#endif // SPISLAVE_H
