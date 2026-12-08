/* qqueues standalone check.
 * Build: gcc -std=c99 -I. qqueues.c qcritical.c example.c -o example
 */
#include "qqueues.h"
#include <stdio.h>

static qUINT32_t storage[ 4 ];

int main( void ) {
    qQueue_t q;
    qUINT32_t in, out;
    unsigned i;

    if( !qQueue_Setup( &q, storage, sizeof( qUINT32_t ), 4u ) ) {
        (void)printf( "qqueues fail: Setup returned qFalse\n" );
        return 1;
    }
    for( i = 1u; i <= 3u; ++i ) {
        in = (qUINT32_t)i * 10u;
        /* pos=1 -> insert at back (FIFO) */
        if( !qQueue_Send( &q, &in, (qQueue_InsertMode_t)1u ) ) {
            (void)printf( "qqueues fail: Send %u returned qFalse\n", i );
            return 2;
        }
    }
    (void)printf( "count after 3 sends: %u\n", (unsigned)qQueue_Count( &q ) );

    while( qQueue_Receive( &q, &out ) ) {
        (void)printf( "received: %lu\n", (unsigned long)out );
    }
    (void)printf( "empty=%d, available slots=%u\n",
                  (int)qQueue_IsEmpty( &q ),
                  (unsigned)qQueue_ItemsAvailable( &q ) );

    return ( ( qQueue_Count( &q ) == 0u ) && qQueue_IsEmpty( &q ) ) ? 0 : 3;
}
