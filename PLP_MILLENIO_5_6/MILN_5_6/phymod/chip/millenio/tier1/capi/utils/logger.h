/**
 * @file     logger.h
 * @author   FW Team
 * @date     9/20/2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   logging utility file
 *
 * @section
 * 
 */

/** @file logger.h
 * Routines for logging output to stdout and a specified file.
 */

#ifndef LOGGER_H_
#define LOGGER_H_

#ifndef EXCLUDE_STD_HEADERS
#include <stdio.h>
#endif

#ifndef __linux
#ifdef __cplusplus
extern "C" {
#endif
#endif

typedef struct logger_s {
    char fname[FILENAME_MAX]; /* < file name of log file.*/
    FILE* fp; /*< file handle.*/
    int verbose_level; /*< verbose level of logger.*/
} logger_t;

/** Open log file with the provided file name and set the verbose level.
 * @param fname 0 to disable log file or pointer to the name of the file.
 * @param overwrite_mode. If nonzero, a new log file and a backup of the
 *        exist log file of the same name will be created; otherwise,
 *        new contents will be appended to the existing log file.
 * @param verbose_level default verbose level
 * @retval 0 log file opens successfully
 * @retval 1 cannot open log file
 * @retval 2 a log file is open and in use. This happens when this function is
 *  called multiple times without calling logger_close() in between.
 */
int logger_open(const char* fname, int verbose_level, int overwrite_mode);

/** Set the new verbose level for log, return previous level.
 * @param verbose_level new verbose level
 * @return the previous verbose level
 */
int logger_set_verbose_level(int verbose_level);

/** Write message to the logger with the designated verbose level.
 * @param message_verbose_level verbose level for the current message
 * @param format format string as in printf
 * @param ... additional variables used as in printf
 * @return the number of characters written.
 */
int plp_millenio_logger_write(int message_verbose_level, const char* format, ...);
int logger_write_direc( const char* format, ...);
/** Write message to the logger only with the designated verbose level.
 * @param message_verbose_level verbose level for the current message
 * @param format format string as in printf
 * @param ... additional variables used as in printf
 * @return the number of characters written.
 */
int logger_only_write(int message_verbose_level, const char* format, ...);

/** Insert a time stamp in a file along with additional information.
 * @param msg an arbitary string, usually for an action, that will be
 *  shown along with the time stamp.
 */
void logger_print_timestamp(const char* msg);

/** Close log file.
 *
 * @remarks This function is registered to atexit(). So it is called
 *  automatically upon end of program. It can be also called in the middle
 *  of a program so as to switch to another log file.
 */
void logger_close(void);

#if defined(__C51__) || defined(__CX51__)
#define dprintf(...) void(0)
#define ddprintf(mvl, ...) void(0)
#else
#ifdef DLL_PROJECT
#define dprintf(...)
#else
#define dprintf(...) plp_millenio_logger_write(-1, __VA_ARGS__)
#define logprintf(...) logger_only_write(-1, __VA_ARGS__)
#endif
#define dprintf_time(...) logger_print_timestamp(__VA_ARGS__)
#define ddprintf(mvl, ...) plp_millenio_logger_write(mvl, __VA_ARGS__)
#define LogMsgLevel(level, fmt, ...) plp_millenio_logger_write(-1, fmt, __VA_ARGS__)
#endif

#ifndef __linux
#ifdef __cplusplus
}
#endif
#endif

#endif /* LOGGER_H_ */
