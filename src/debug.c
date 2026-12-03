#include "internal.h"

#include <poll.h>
#include <signal.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

void paw_debug( data d )
{
    paw_debug_bytes_type( d, DUMP_RAW );
}

bool paw_should_log( int process_level, int level )
{
    return ( process_level <= level );
}

void paw_log( process *p, int level, char *prefix, char *color, char *format, ... )
{
    if ( paw_should_log( p->log_level, level ) )
    {
        va_list args;
        va_start( args, format );

        printf( "%s%s%s ", color, prefix, ANSI_COLOR_RESET );
        vprintf( format, args );
        printf( "\n" );

        va_end( args );
    }
}

void paw_debug_bytes_type( data d, int via )
{
    int            bytes_per_line;
    int            max_bytes_per_line = 16;
    int            x;
    uint8_t        current_byte;
    size_t         max_index = d.len - 1;
    struct winsize w;

    ioctl( STDOUT_FILENO, TIOCGWINSZ, &w );

    bytes_per_line = ( w.ws_col - 20 ) / 4;
    bytes_per_line = ( bytes_per_line / 4 ) * 4;

    if ( bytes_per_line > max_bytes_per_line || bytes_per_line < 4 )
    {
        bytes_per_line = max_bytes_per_line;
    }

    for ( size_t i = 0; i < d.len; i += bytes_per_line )
    {
        if ( via == DUMP_RX )
        {
            printf( ANSI_COLOR_GRAY "-> " ANSI_COLOR_RESET );
        }
        else if ( via == DUMP_TX )
        {
            printf( ANSI_COLOR_GRAY "<- " ANSI_COLOR_RESET );
        }
        else if ( via == DUMP_RAW )
        {
            printf( ANSI_COLOR_GRAY "-- " ANSI_COLOR_RESET );
        }
        printf( ANSI_COLOR_GRAY "%08zx: " ANSI_COLOR_RESET, i );

        for ( int x = 0; x < bytes_per_line; x++ )
        {
            if ( x % 4 == 0 && x > 0 )
            {
                printf( " " );
            }
            if ( i + x > max_index )
            {
                printf( "   " );
            }
            else
            {
                current_byte = d.data[i + x];
                if ( current_byte > MIN_PRINTABLE_BYTE && current_byte < MAX_PRINTABLE_BYTE )
                {
                    printf( "%2x ", current_byte );
                }
                else
                {
                    printf( ANSI_COLOR_CYAN "%02x " ANSI_COLOR_RESET, current_byte );
                }
            }
        }

        printf( "| " );
        for ( x = 0; x < bytes_per_line; x++ )
        {
            if ( i + x > max_index )
            {
                break;
            }
            current_byte = d.data[i + x];
            if ( current_byte > MIN_PRINTABLE_BYTE && current_byte < MAX_PRINTABLE_BYTE )
            {
                printf( "%c", current_byte );
            }
            else
            {
                printf( ANSI_COLOR_CYAN "@" ANSI_COLOR_RESET );
            }
        }
        printf( "\n" );
    }

    printf( "\n" );
}
