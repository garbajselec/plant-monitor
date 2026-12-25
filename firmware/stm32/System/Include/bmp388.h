/*
 * bmp388.h
 *
 *  Created on: 3 Dec 2026
 *      Author: matic
 */

#ifndef INCLUDE_BMP388_H_
#define INCLUDE_BMP388_H_

#include <stdint.h>
#include "i2c_bus.h"


typedef struct{
	int16_t c0;
	int16_t c1;
	int32_t c00;
	int32_t c10;
	int16_t c01;
	int16_t c11;
	int16_t c20;
	int16_t c21;
	int16_t c30;
	int16_t c31;
	int16_t c40;
}bmp388_coefficients_t;

void bmp388_test(void);
i2c_bus_err_t bmp388_init(void);
i2c_bus_err_t bmp388_read(uint8_t reg, uint8_t* reg_data, uint8_t amount_of_data);
i2c_bus_err_t bmp388_write(uint8_t reg, uint8_t reg_data);
i2c_bus_err_t bmp388_get_press(float *t_c, float *p_pa);
i2c_bus_err_t bmp388_standby_mode(void);
#endif /* INCLUDE_BMP388_H_ */
