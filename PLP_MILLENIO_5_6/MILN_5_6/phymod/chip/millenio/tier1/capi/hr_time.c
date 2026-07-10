/* $Id: hr_time.c 389 2014-03-17 23:39:34Z binliu $
 *
 *  Broadcom Confidential/Proprietary.
 *  Copyright (c) 2020 Broadcom All rights reserved.
 */

/** @file hr_time.c
 * Implementation of high-resolution timer in Microsoft Windows.
 */
#ifdef GTEST
#include <unistd.h>
#endif
#include "utils/hr_time.h"
#ifdef __linux
#include <phymod/phymod.h>
#endif

#ifndef __linux
hr_time_t hr_time(hr_time_t* p)
{
    hr_time_t tm;
    QueryPerformanceCounter(&tm);

    if (p) {
        *p = tm;
    }
    return tm;
}

CAPI_DOUBLE hr_difftime(hr_time_t end, hr_time_t begin)
{
    static LARGE_INTEGER freq = { 0 };
    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }

    return (end.QuadPart - begin.QuadPart) / (CAPI_DOUBLE)(freq.QuadPart);
}

CAPI_DOUBLE hr_time_since(hr_time_t begin)
{
    return hr_difftime(hr_time(NULL), begin);
}

unsigned int chk_timer_expired(uint8_t is_1st, CAPI_DOUBLE ms_counter)
{
    static hr_time_t tstart;
    CAPI_DOUBLE time_diff;

    if (is_1st) {
        hr_time(&tstart);
        return 0;
    }

    time_diff = hr_time_since(tstart);
/*return time_diff; */
#if 1
    if (time_diff > ms_counter)
        return 1;
    else
        return 0;
#endif
}

void hr_delay(uint32_t time_in_usec)
{
    LARGE_INTEGER freq;
    hr_time_t tm_end, tm_now;

    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&tm_end);
    tm_end.QuadPart += (freq.QuadPart * time_in_usec) / 1000000;

    do {
        QueryPerformanceCounter(&tm_now);
    } while (tm_now.QuadPart <= tm_end.QuadPart);
}
#endif


#if defined _WIN32
CAPI_DOUBLE get_elapsed_ms(void *liStart)
{
     LARGE_INTEGER Frequency;
     CAPI_DOUBLE dftDuration ;
     LONGLONG llTimeDiff;
      LARGE_INTEGER liStop;
      LARGE_INTEGER *liStart_ptr = (LARGE_INTEGER *)liStart;

    if(!QueryPerformanceFrequency(&Frequency))
        return 0;      /* Installed hardware does not support high-resolution counter */
    else
    {
      /* Stop time measurement */
      QueryPerformanceCounter(&liStop);

      llTimeDiff = liStop.QuadPart - liStart_ptr->QuadPart;

      /* To get duration in milliseconds */
      dftDuration = (CAPI_DOUBLE) llTimeDiff * 1000.0 / (CAPI_DOUBLE) Frequency.QuadPart;
      return dftDuration;
    }
}
#endif
/** add system delay for seconds.
 * @param secs seconds.
 * @return 
 */
void plp_millenio_delay_s(unsigned int secs)
{
#ifdef __linux
    PHYMOD_SLEEP(secs);
#else
    Sleep(secs * 1000);
#endif
}

/** add system delay for mseconds.
 * @param secs mseconds.
 * @return 
 */
void plp_millenio_delay_ms(unsigned int msecs)
{
#ifdef __linux
    PHYMOD_USLEEP(msecs*1000);
#else
    Sleep(msecs);
#endif
}

/** add system delay for microseconds.
 * @param usecs microseconds.
 * @return 
 */
void plp_millenio_delay_us(unsigned int usecs)
{
#ifdef __linux
    PHYMOD_USLEEP(usecs);
#else
    hr_delay(usecs);
#endif
}

