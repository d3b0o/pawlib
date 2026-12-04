#include "internal.h"
#include "pawlib.h"

#include <poll.h>
#include <signal.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

static bool paw_debug_forced()
{
    static int cached = -1;
    if ( cached < 0 )
        cached = paw_is_argflag( "DEBUG" ) ? true : false;
    return cached;
}

bool paw_should_log( process *p, int level )
{
    if ( paw_debug_forced() )
        return true;
    return p->log_level >= level;
}

void paw_log( process *p, int level, char *prefix, char *color, char *format, ... )
{
    if ( paw_should_log( p, level ) )
    {
        va_list args;
        va_start( args, format );

        printf( "%s%s%s ", color, prefix, ANSI_COLOR_RESET );
        vprintf( format, args );
        printf( "\n" );

        va_end( args );
    }
}

void paw_hexdump_file( char *filename, data d )
{
    FILE *f;

    f = fopen( filename, "w" );
    if ( f == NULL )
    {
        printf( "Error opening file" );  // TODO: Change to paw_error
        return;
    }

    paw_hexdump_core( f, d, DUMP_RAW );
    fclose( f );
}

void paw_debug_core( FILE *out, process *p, data d, int via, int level )
{
    if ( paw_should_log( p, level ) )
    {
        paw_hexdump_core( out, d, via );
    }
}

void paw_hexdump_core( FILE *out, data d, int via )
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
            fprintf( out, ANSI_COLOR_GRAY PAW_TX_PREFIX " " ANSI_COLOR_RESET );
        }
        else if ( via == DUMP_TX )
        {
            fprintf( out, ANSI_COLOR_GRAY PAW_RX_PREFIX " " ANSI_COLOR_RESET );
        }
        else if ( via == DUMP_RAW )
        {
            fprintf( out, ANSI_COLOR_GRAY PAW_RAW_PREFIX " " ANSI_COLOR_RESET );
        }
        fprintf( out, ANSI_COLOR_GRAY "%08zx: " ANSI_COLOR_RESET, i );

        for ( int x = 0; x < bytes_per_line; x++ )
        {
            if ( x % 4 == 0 && x > 0 )
            {
                fprintf( out, " " );
            }
            if ( i + x > max_index )
            {
                fprintf( out, "   " );
            }
            else
            {
                current_byte = d.data[i + x];
                if ( current_byte > MIN_PRINTABLE_BYTE && current_byte < MAX_PRINTABLE_BYTE )
                {
                    fprintf( out, "%2x ", current_byte );
                }
                else
                {
                    fprintf( out, ANSI_COLOR_CYAN "%02x " ANSI_COLOR_RESET, current_byte );
                }
            }
        }

        fprintf( out, "| " );
        for ( x = 0; x < bytes_per_line; x++ )
        {
            if ( i + x > max_index )
            {
                break;
            }
            current_byte = d.data[i + x];
            if ( current_byte > MIN_PRINTABLE_BYTE && current_byte < MAX_PRINTABLE_BYTE )
            {
                fprintf( out, "%c", current_byte );
            }
            else
            {
                fprintf( out, ANSI_COLOR_CYAN "@" ANSI_COLOR_RESET );
            }
        }
        fprintf( out, "\n" );
    }

    fprintf( out, "\n" );
}
