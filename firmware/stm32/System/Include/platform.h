/*
 * platform.h
 *
 *  Created on: 18 Nov 2026
 *      Author: matic
 */

#ifndef INCLUDE_PLATFORM_H_
#define INCLUDE_PLATFORM_H_



#include <stdint.h>


typedef struct{
	uint32_t	time_mark;
	uint32_t	elapsed_time;
} platform_stopwatch_handle_t;



void platform_stopwatch_set_time_mark(platform_stopwatch_handle_t *stopwatch);
uint32_t platform_stopwatch_update(platform_stopwatch_handle_t *stopwatch);
uint8_t platform_stopwatch_has_X_ms_passed(platform_stopwatch_handle_t *stopwatch, uint32_t x);





#endif /* INCLUDE_PLATFORM_H_ */
