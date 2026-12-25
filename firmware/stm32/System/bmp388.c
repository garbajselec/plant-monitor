/*
 * bmp388.c
 *
 *  Created on: 3 Dec 2026
 *      Author: matic
 */

#include "bmp388.h"
#include "i2c_bus.h"
#include "stm32l0xx_hal.h"

#define BMP388_ADDR  0x77


bmp388_coefficients_t c;


static int32_t sign_extend(uint32_t v, uint8_t bits){
    if (v & (1u << (bits - 1)))
        return (int32_t)v - (int32_t)(1u << bits);
    return (int32_t)v;
}

static void bmp388_decode_coefficients(const uint8_t *b, bmp388_coefficients_t *coef){
    coef->c0  = sign_extend((b[0] << 4) | (b[1] >> 4), 12);
    coef->c1  = sign_extend(((b[1] & 0x0F) << 8) | b[2], 12);
    coef->c00 = sign_extend(((uint32_t)b[3] << 12) | (b[4] << 4) | (b[5] >> 4), 20);
    coef->c10 = sign_extend(((uint32_t)(b[5] & 0x0F) << 16) | (b[6] << 8) | b[7], 20);
    coef->c01 = sign_extend((b[8]  << 8) | b[9],  16);
    coef->c11 = sign_extend((b[10] << 8) | b[11], 16);
    coef->c20 = sign_extend((b[12] << 8) | b[13], 16);
    coef->c21 = sign_extend((b[14] << 8) | b[15], 16);
    coef->c30 = sign_extend((b[16] << 8) | b[17], 16);
    coef->c31 = sign_extend((b[18] << 4) | (b[19] >> 4), 12);
    coef->c40 = sign_extend(((b[19] & 0x0F) << 8) | b[20], 12);
}

static i2c_bus_err_t bmp388_read_coefficients(bmp388_coefficients_t *c){
    uint8_t b[21];
    i2c_bus_err_t err = bmp388_read(0x10, b, sizeof b);
    if (err != I2C_OK) return err;
    bmp388_decode_coefficients(b, c);
    return I2C_OK;
}

void bmp388_test(void){
	bmp388_read_coefficients(&c);
}


 i2c_bus_err_t bmp388_write(uint8_t reg, uint8_t reg_data){
	uint8_t buf[2] = {reg, reg_data};
	return i2c_bus_transmit(buf, 2, BMP388_ADDR << 1);
}

i2c_bus_err_t bmp388_read(uint8_t reg, uint8_t* reg_data, uint8_t amount_of_data){
	i2c_bus_err_t err = i2c_bus_transmit(&reg, 1, BMP388_ADDR << 1);
	if(err != I2C_OK)
		return err;
	return i2c_bus_receive(reg_data, amount_of_data, BMP388_ADDR << 1);
}

i2c_bus_err_t bmp388_init(void){

    uint8_t v;
    i2c_bus_err_t e;

    if ((e = bmp388_read(0x0D, &v, 1)) != I2C_OK) return e;
    if (v != 0x11) return I2C_ERROR;                 // wrong chip

    bmp388_write(0x0C, 0x09);                        // soft reset
    for (int i = 0; i < 50; i++) {                   // wait COEF_RDY + SENSOR_RDY
        HAL_Delay(5);
        if (bmp388_read(0x08, &v, 1) == I2C_OK && (v & 0xC0) == 0xC0) break;
    }
    if ((v & 0xC0) != 0xC0) return I2C_ERROR;

    if ((e = bmp388_read_coefficients(&c)) != I2C_OK) return e;
    bmp388_write(0x06, 0x01);
    bmp388_write(0x07, 0x00);
    bmp388_write(0x09, 0x00);
}


i2c_bus_err_t bmp388_get_press(float *t_c, float *p_pa){

    uint8_t v, b[6];
    const float kP = 1572864.0f, kT = 524288.0f;     // 2x pressure, 1x temp
    i2c_bus_err_t e;


    bmp388_write(0x08, 0x07);                        // continuous P + T

    for (int i = 0; i < 300; i++) {                  // wait PRS_RDY + TMP_RDY (up to 3 s)
        HAL_Delay(10);
        if (bmp388_read(0x08, &v, 1) == I2C_OK && (v & 0x30) == 0x30) break;
    }
    if ((v & 0x30) != 0x30) return I2C_ERROR;

    if ((e = bmp388_read(0x00, b, 6)) != I2C_OK) return e;
    float pr = sign_extend(((uint32_t)b[0] << 16) | (b[1] << 8) | b[2], 24) / kP;
    float tr = sign_extend(((uint32_t)b[3] << 16) | (b[4] << 8) | b[5], 24) / kT;

    *t_c  = c.c0 * 0.5f + c.c1 * tr;
    *p_pa = c.c00 + pr*(c.c10 + pr*(c.c20 + pr*(c.c30 + pr*c.c40)))
          + tr*c.c01 + tr*pr*(c.c11 + pr*(c.c21 + pr*c.c31));
    return I2C_OK;
}

i2c_bus_err_t bmp388_standby_mode(void){
	return(bmp388_write(0x08, 0x00));
}







