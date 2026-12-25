/*
 * i2c_bus.h
 *
 *  Created on: 17 Nov 2026
 *      Author: matic
 */

#ifndef INCLUDE_I2C_BUS_H_
#define INCLUDE_I2C_BUS_H_



typedef enum{	I2C_OK,
				I2C_ERROR
}i2c_bus_err_t;


i2c_bus_err_t i2c_bus_transmit(uint8_t* data, uint16_t amount_of_data, uint16_t addr);
i2c_bus_err_t i2c_bus_receive(uint8_t* buf, uint16_t amount_of_data, uint16_t addr);


#endif /* INCLUDE_I2C_BUS_H_ */
