#include "internal.h"
#include "pawlib.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

data paw_recv( process *p, int size )
{
    data d = paw_init_data_size( size );
    d.len  = read( p->pout, d.data, d.size );

    paw_debug( p, d, DUMP_RX );

    return d;
}

data paw_recvline( process *p )
{
    data    d = paw_init_data();
    uint8_t b;

    while ( read( p->pout, &b, 1 ) == 1 )
    {
        paw_append_byte( &d, b );
        if ( b == '\n' )
        {
            break;
        }
    }

    paw_debug( p, d, DUMP_RX );

    return d;
}

data paw_recvuntil_n( process *p, char *delimiter, int delimiter_len )
{
    data    d = paw_init_data();
    uint8_t b;

    while ( read( p->pout, &b, 1 ) == 1 )
    {
        paw_append_byte( &d, b );
        if ( memmem( d.data, d.len, delimiter, delimiter_len ) != NULL )
        {
            break;
        }
    }

    paw_debug( p, d, DUMP_RX );

    return d;
}
