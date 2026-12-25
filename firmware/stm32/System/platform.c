/*
 * platform.c
 *
 *  Created on: 18 Nov 2026
 *      Author: matic
 */




#include "platform.h"
#include "stm32l0xx_hal.h"






void platform_stopwatch_set_time_mark(platform_stopwatch_handle_t *stopwatch){
	stopwatch->time_mark = HAL_GetTick();
}

uint32_t platform_stopwatch_update(platform_stopwatch_handle_t *stopwatch){

	stopwatch->elapsed_time = HAL_GetTick() - stopwatch->time_mark;

	return stopwatch->elapsed_time;
}



uint8_t platform_stopwatch_has_X_ms_passed(platform_stopwatch_handle_t *stopwatch, uint32_t x){

	platform_stopwatch_update(stopwatch);

	if ( stopwatch->elapsed_time > x )
		return 1;
	else
		return 0;
}
