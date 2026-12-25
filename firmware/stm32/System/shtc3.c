/*
 * shtc3.c
 *
 *  Created on: 31 Oct 2026
 *      Author: matic
 */

#include "shtc3.h"
#include "i2c_bus.h"

#define SHTC3_ADDR 0x70
#define DATA_LENGTH 2


static shtc3_err shtc3_calculate_data(shtc3_values_t* shtc3, uint16_t raw_temp, uint16_t raw_hum);


uint8_t wake_up_cmd[2] = {0x35, 0x17};
uint8_t sleep_cmd[2] = {0xB0, 0x98};
uint8_t read_t_first_cmd[2] = {0x7C, 0xA2};

shtc3_values_t shtc3;

static uint8_t crcCheck(uint8_t* data){

	uint8_t crc = 0xFF;
	uint8_t polinom = 0x31;

	crc = crc ^ data[0];
	for(uint8_t i = 0; i != 8; i++){
		if((crc & 0x80) == 0x80){
			crc = crc << 1;
			crc ^= polinom;
		}
		else {
			crc = crc << 1;
		}
	}
	crc = crc ^ data[1];
	for(uint8_t i = 0; i !=8; i++){
		if((crc & 0x80) == 0x80){
			crc = crc << 1;
			crc ^= polinom;
		}
		else {
			crc = crc << 1;
		}
	}
	return crc;
}


shtc3_err shtc3_get_data(shtc3_values_t* shtc3){

	uint8_t buf[6];

	if(i2c_bus_transmit(wake_up_cmd, 2, SHTC3_ADDR << 1) != I2C_OK)
		return SHTC3_ERR_BUS;

	if(i2c_bus_transmit(read_t_first_cmd, 2, SHTC3_ADDR << 1) != I2C_OK)
		return SHTC3_ERR_BUS;

	if(i2c_bus_receive(buf, 6, SHTC3_ADDR << 1) != I2C_OK)
		return SHTC3_ERR_BUS;

	uint8_t data[2] = {buf[0], buf[1]};
	if(crcCheck(data) != buf[2]) return SHTC3_ERR_CRC;

	data[0] = buf[3];
	data[1] = buf[4];
	if(crcCheck(data) != buf[5]) return SHTC3_ERR_CRC;

	uint16_t raw_temp = (buf[0] << 8) | buf[1];
	uint16_t raw_hum = (buf[3] << 8) | buf[4];

	return shtc3_calculate_data(shtc3, raw_temp, raw_hum);

}

static shtc3_err shtc3_calculate_data(shtc3_values_t* shtc3, uint16_t raw_temp, uint16_t raw_hum){

	uint32_t calculated_hum = ((10000 * raw_hum) + 32768) / (1 << 16);
	int32_t calculated_temp = -4500 + (((17500 * raw_temp) + 32768) / (1 << 16));

	shtc3->hum_rh100 = calculated_hum;
	shtc3->temp_c100 = calculated_temp;

	return SHTC3_OK;
}

uint16_t shtc3_get_temp_c100(void){
	shtc3_get_data(&shtc3);
	if(i2c_bus_transmit(sleep_cmd, 2, SHTC3_ADDR << 1) != I2C_OK)
		return 222;
	return shtc3.temp_c100;
}

uint16_t shtc3_get_hum_rh100(void){
	shtc3_get_data(&shtc3);
	if(i2c_bus_transmit(sleep_cmd, 2, SHTC3_ADDR << 1) != I2C_OK)
		return 222;
	return shtc3.hum_rh100;
}





