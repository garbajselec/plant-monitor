/*
 * i2c_bus.c
 *
 *  Created on: 17 Nov 2026
 *      Author: matic
 */

#include "stm32l0xx_hal.h"
#include "i2c_bus.h"

extern I2C_HandleTypeDef hi2c1;

i2c_bus_err_t i2c_bus_transmit(uint8_t* data, uint16_t amount_of_data, uint16_t addr){
	return((HAL_I2C_Master_Transmit(&hi2c1, addr, data, amount_of_data, 100) == HAL_OK) ? I2C_OK : I2C_ERROR);
}

i2c_bus_err_t i2c_bus_receive(uint8_t* data, uint16_t amount_of_data, uint16_t addr){
	return((HAL_I2C_Master_Receive(&hi2c1, addr, data, amount_of_data, 100) == HAL_OK) ? I2C_OK : I2C_ERROR);
}


