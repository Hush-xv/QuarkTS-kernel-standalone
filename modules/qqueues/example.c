/* qqueues standalone check.
 * Build: gcc -std=c99 -I. qqueues.c qcritical.c example.c -o example
 */
#include "qqueues.h"
#include <stdio.h>

static qUINT32_t storage[ 4 ];

int main( void ) {
    qQueue_t queue;
    qUINT32_t in, out;
    unsigned i;

    if( !qQueue_Setup( &queue, storage, sizeof( qUINT32_t ), 4u ) ) {
        (void)printf( "qqueues fail: Setup returned qFalse\n" );
        return 1;
    }
    for( i = 1u; i <= 3u; ++i ) {
        in = (qUINT32_t)i * 10u;
        /* pos=1 -> insert at back (FIFO) */
        if( !qQueue_Send( &queue, &in, (qQueue_InsertMode_t)1u ) ) {
            (void)printf( "qqueues fail: Send %u returned qFalse\n", i );
            return 2;
        }
    }
    (void)printf( "count after 3 sends: %u\n", (unsigned)qQueue_Count( &queue ) );

    while( qQueue_Receive( &queue, &out ) ) {
        (void)printf( "received: %lu\n", (unsigned long)out );
    }
    (void)printf( "empty=%d, available slots=%u\n",
                  (int)qQueue_IsEmpty( &queue ),
                  (unsigned)qQueue_ItemsAvailable( &queue ) );

    return ( ( qQueue_Count( &queue ) == 0u ) && qQueue_IsEmpty( &queue ) ) ? 0 : 3;
}
