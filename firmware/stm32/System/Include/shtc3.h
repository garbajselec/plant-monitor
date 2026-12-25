/*
 * shtc3.h
 *
 *  Created on: 31 Oct 2026
 *      Author: matic
 */

#ifndef INCLUDE_SHTC3_H_
#define INCLUDE_SHTC3_H_

#include <stdint.h>


typedef enum {	SHTC3_OK,
				SHTC3_ERR_BUS,
				SHTC3_ERR_CRC
}shtc3_err;



typedef struct{
	int16_t temp_c100;
	uint16_t hum_rh100;
}shtc3_values_t;

shtc3_err sthc3_init(void);
shtc3_err shtc3_get_data(shtc3_values_t* shtc3);
uint16_t shtc3_get_temp_c100(void);
uint16_t shtc3_get_hum_rh100(void);



#endif /* INCLUDE_SHTC3_H_ */
