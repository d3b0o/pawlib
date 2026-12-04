#include "internal.h"
#include "pawlib.h"

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void paw_sendline( process *p, data d )
{
    data nd;
    nd = d;
    paw_append_byte( &nd, 0xa );
    if ( !paw_send_core( p, nd ) )
    {
        paw_error( p, "paw_sendline: %s", strerror( errno ) );
    }

    paw_debug( p, nd, DUMP_TX );
}

void paw_send( process *p, data d )
{
    paw_send_core( p, d );
    if ( !paw_send_core( p, d ) )
    {
        paw_error( p, "paw_send: %s", strerror( errno ) );
    }
    paw_debug( p, d, DUMP_TX );
}

int paw_send_core( process *p, data d )
{
    ssize_t n = write( p->pin, d.data, d.len );
    return n != -1;
}
