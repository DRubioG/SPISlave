/**
 * @file SPISlave.cpp
 * @author Soceame (soceame@gmail.com)
 * @version 1.0
 * @date 2025-11-09
 * 
 */
#include "SPISlave.h"

// Global reference of the SPISlave object.
SPISlave* global_spi_slave = nullptr;

// This flag avoid problems with the concurrence between callbacks.
volatile bool interrupt_flag = false;


/**
 *  * @brief Construct a new spi slave object.
 * 
 * @param pinCS This is the CS SPI pin (Chip Select)
 * @param pinMOSI This is the MOSI SPI pin (Master Output-Slave Input)
 * @param pinMISO This is the MISO pin (Master Input-Slave Output)
 * @param pinSCK This is the SCK pin (SPI Clock)
 */
SPISlave::SPISlave(int pinCS, int pinMOSI, int pinMISO, int pinSCK) {
    _pinCS = pinCS;
    _pin_mosi = pinMOSI;
    _pin_miso = pinMISO;
    _pin_sck = pinSCK;
}

/**
 * @brief This method configures all the internal paremeters of the class.
 * 
 */
void SPISlave::begin() {
    // Pinout configuration.
    pinMode(_pinCS, INPUT_PULLUP);  // Pull-up input for CS pin
    pinMode(_pin_miso, OUTPUT);      // Output for the MISO pin
    pinMode(_pin_mosi, INPUT);       // Input for the MOSI pin
    pinMode(_pin_sck, INPUT);        // Input for the SCK pin

    // Interrupts configuration
    global_spi_slave = this; // Assignation of the global pointer.
    attachInterrupt(digitalPinToInterrupt(_pinCS), csInterrupt, FALLING);  // Falling edge interruption for the CS.
    attachInterrupt(digitalPinToInterrupt(_pin_sck), sckInterrupt, RISING); // Rising edge interruption for the SCK.
}

/**
 * @brief This method is the callback of the SPI CS pin.
 * 
 */
void SPISlave::csInterrupt() {
    if (global_spi_slave) {
        // To protect the shared variables
        if (!interrupt_flag) {
            interrupt_flag = true;

            global_spi_slave->_rx_data = 0;             // Clean the reception buffer.
            global_spi_slave->_bit_index = 0;           // Restart the index of the SCK rising edge.
            global_spi_slave->_cs_active = true;       // Activation of the CS option.

            interrupt_flag = false; // Unlock the shared variables.
        }
    }
}

/**
 * @brief This method is the callback of the SPI SCK pin.
 * 
 */
void SPISlave::sckInterrupt() {
    if (global_spi_slave && global_spi_slave->_cs_active) {
        // To protect the shared variables.
        if (!interrupt_flag) {
            interrupt_flag = true;

// This is the reading process.
            if (digitalRead(global_spi_slave->_pin_mosi) == HIGH) {
// Saving the read values.
                global_spi_slave->_rx_data |= (1 << ((global_spi_slave->_size-1) - global_spi_slave->_bit_index));  
            }

// This is the writing process.
            if ((global_spi_slave->_tx_data >> ((global_spi_slave->_size-1) - global_spi_slave->_bit_index)) & 1) {
                digitalWrite(global_spi_slave->_pin_miso, HIGH);  // Send 1
            } else {
                digitalWrite(global_spi_slave->_pin_miso, LOW);   // Send 0
            }

// Increment the index.
            global_spi_slave->_bit_index++;

// If it is read the SPI size data, then the variables will clean and the 
// propiertary function is called.
            if (global_spi_slave->_bit_index >= global_spi_slave->getSpiSize()) {
                global_spi_slave->_bit_index = 0;  // Restart the index.
                global_spi_slave->_cs_active = false;   // Disable CS option.

				global_spi_slave->_function();  // Called the property function.
            }

            interrupt_flag = false; // Unlock the shared variables.
        }
    }
}

/**
 * @brief Set the Spi Size object.
 * 
 * @param size Size of the communication in bits
 */
void SPISlave::setSpiSize(int size) {
    _size = size;
}

/**
 * @brief Get the Spi Size object.
 * 
 * @return int Value of the size of the SPI.
 */
int SPISlave::getSpiSize() {
    return _size;  // Devolvemos el tamaño de los datos configurado
}

/**
 * @brief Get the Data object.
 * 
 * @return uint8_t Value read using SPI.
 */
uint8_t SPISlave::getData() {
    return _rx_data;
}

/**
 * @brief Set the Data object.
 * 
 * @param data Value returned.
 */
void SPISlave::setData(uint8_t data) {
    _tx_data = data;
}

/**
 * @brief This method allows to call a propietary function when the SPI finish
 * a transanction.
 * 
 * @param function Function called. 
 */
void SPISlave::callback(Function function) {
    _function = function;
}
