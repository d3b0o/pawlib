#ifndef PAWLIB_H
#define PAWLIB_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GRAY    "\x1b[90m"
#define ANSI_COLOR_RESET   "\x1b[0m"
#define ANSI_COLOR_CYAN    "\e[0;36m"
#define ANSI_COLOR_MAGENTA "\e[0;35m"
#define ANSI_COLOR_BLUE    "\e[0;34m"

#define PAW_INFO_PREFIX  "[i]"
#define PAW_WARN_PREFIX  "[w]"
#define PAW_ERROR_PREFIX "[e]"
#define PAW_DEBUG_PREFIX "[d]"
#define PAW_TX_PREFIX    "<-"
#define PAW_RX_PREFIX    "->"
#define PAW_RAW_PREFIX   "--"

#define MIN_PRINTABLE_BYTE 33
#define MAX_PRINTABLE_BYTE 126

#define paw_add( p, s )       paw_add_data( ( p ), (uint8_t *) ( s ), sizeof( s ) - 1 )
#define paw_recvuntil( p, s ) paw_recvuntil_n( ( p ), ( s ), sizeof( s ) - 1 )
#define paw_add_repeat( p, s, times )                                                              \
    paw_add_repeat_data( ( p ), (uint8_t *) ( s ), sizeof( s ) - 1, ( times ) )

#define paw_info( p, s, ... )                                                                      \
    paw_log( ( p ), PAW_LOG_INFO, PAW_INFO_PREFIX, ANSI_COLOR_BLUE, s, ##__VA_ARGS__ )
#define paw_warn( p, s, ... )                                                                      \
    paw_log( ( p ), PAW_LOG_WARN, PAW_WARN_PREFIX, ANSI_COLOR_MAGENTA, s, ##__VA_ARGS__ )
#define paw_error( p, s, ... )                                                                     \
    paw_log( ( p ), PAW_LOG_ERROR, PAW_ERROR_PREFIX, ANSI_COLOR_RED, s, ##__VA_ARGS__ )

#define paw_debug( p, d, via ) paw_debug_core( stderr, p, d, via, PAW_LOG_DEBUG )
#define paw_hexdump( d )       paw_hexdump_core( stderr, d, DUMP_RAW )

enum paw_log_level
{
    PAW_LOG_SILENT = 0,
    PAW_LOG_INFO   = 1,
    PAW_LOG_WARN   = 2,
    PAW_LOG_ERROR  = 3,
    PAW_LOG_DEBUG  = 4
};

enum paw_log_type
{
    DUMP_TX  = 0,
    DUMP_RX  = 1,
    DUMP_RAW = 2
};

typedef struct
{
    int   pin;
    int   pout;
    char *name;
    int   pid;
    int   log_level;
} process;

typedef struct
{
    size_t   size;
    uint8_t *data;
    size_t   len;
} data;

typedef uintptr_t addr;

void paw_args( int argc, char **argv );

process *paw_open_process( char *file );

void paw_sendline( process *p, data d );
void paw_send( process *p, data d );

data paw_recv( process *p, int size );
data paw_recvline( process *p );
data paw_recvuntil_n( process *p, char *delimiter, int delimiter_len );

data paw_init_data_size( int size );
data paw_init_data();
void paw_add_data( data *p, uint8_t *data, int size );
void paw_add_repeat_data( data *p, uint8_t *data, int size, int times );
void paw_add_p64( data *d, uintptr_t addr );
addr paw_u64( data d );
void paw_free( data d );

void paw_close( process *p );
void paw_log( process *p, int level, char *prefix, char *color, char *format, ... );

void paw_hexdump_data( FILE *out, data d, int via );
void paw_hexdump_file( char *filename, data d );
void paw_hexdump_core( FILE *out, data d, int via );
void paw_debug_core( FILE *out, process *p, data d, int via, int level );
int  paw_append_byte( data *d, uint8_t c );
bool paw_is_argflag( const char *name );
#endif
