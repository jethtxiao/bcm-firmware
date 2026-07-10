/**
 * @file     hr_time.h
 * @author   FW Team
 * @date     9/20/2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   time utility functions
 *
 */

/** @file hr_time.h
 * High-resolution time related functions in Microsoft Windows environment.
 * A high-resolution time data type is provided along with time and difftime
 * clone from <time.h>. Additional utility functions are also included.
 */
#ifndef HR_TIME_H_
#define HR_TIME_H_

#ifndef __linux
#include <windows.h>
#include <stdint.h>
#endif

#ifndef __linux
typedef LARGE_INTEGER hr_time_t;
#else
typedef int hr_time_t;
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __linux
unsigned int chk_timer_expired(uint8_t is_1st, CAPI_DOUBLE ms_counter);
/** Initialize a hr_time_t variable the same way as time() in <time.h>.
 * @param[in, out] p NULL or a hr_time_t pointer to return current time.
 * @return an hr_time_t variable with the current time.
 */
hr_time_t hr_time(hr_time_t* p);

/** Calculate the time difference between two time stamps.
 * @param end_time the end time
 * @param begin_time the beginning time
 * @return the different between end_time and begin_time.
 */
CAPI_DOUBLE hr_difftime(hr_time_t end_time, hr_time_t begin_time);

/** Calculate the time elapsed since the an earlier stamps.
 * @param begin_time an earlier time stamp
 * @return the time elapsed since begin_time.
 */
CAPI_DOUBLE hr_time_since(hr_time_t begin_time);

/** Delay using hi-resoluation timer.
 * @param time_in_usec
 */
void hr_delay(uint32_t time_in_usec);
#endif

#if defined _WIN32
CAPI_DOUBLE get_elapsed_ms(void *liStart);
#endif
void plp_millenio_delay_s(unsigned int secs);

void plp_millenio_delay_ms(unsigned int msecs);

void plp_millenio_delay_us(unsigned int usecs);

#ifdef __cplusplus
}
#endif

#endif /*HR_TIME_H_ */
