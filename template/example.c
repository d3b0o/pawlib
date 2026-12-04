// #include <pawlib.h>
// #include <stdio.h>
// #include <stdlib.h>
//
// int main()
// {
//     process *p   = paw_open_process( "ls" );
//     p->log_level = PAW_LOG_DEBUG;
//
//     paw_info( p, "example info message" );
//     paw_warn( p, "example warn message" );
//     paw_error( p, "example error message" );
//
//     paw_recv( p, 2 );
//     paw_recvuntil( p, "src" );
//     paw_recvline( p );
//     paw_recvline( p );
//
//     data payload = paw_init_data();
//     paw_add( &payload, "HELLO\n\x00" );
//
//     paw_hexdump( payload );
//     paw_hexdump_file( "out.txt", payload );
//
//     paw_add_repeat( &payload, "AB", 10 );
//
//     paw_sendline( p, payload );
//
//     paw_close( p );
// }
#include <pawlib.h>
#include <stdio.h>
#include <stdlib.h>

int main()
{
    process *p   = paw_open_process( "/bin/bash" );
    p->log_level = PAW_LOG_DEBUG;

    paw_info( p, "example info message" );
    paw_warn( p, "example warn message" );
    paw_error( p, "example error message" );

    data payload = paw_init_data();
    paw_add( &payload, "HELLO\n\x00" );

    paw_hexdump( payload );
    paw_hexdump_file( "out.txt", payload );

    paw_add_repeat( &payload, "AB", 10 );

    paw_sendline( p, payload );
    paw_recvline( p );

    paw_close( p );
}
