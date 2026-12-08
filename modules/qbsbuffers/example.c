/* qbsbuffers standalone usage example.
 * Minimal dependency set: qbsbuffers.c + qbsbuffers.h + qtypes.h + qconfig.h
 * Build:  gcc -std=c99 -I. example.c qbsbuffers.c -o example
 * ( qconfig.h must keep Q_BYTE_SIZED_BUFFERS == 1 )
 */
#include "qbsbuffers.h"
#include <stdio.h>

static qUINT8_t storage[ 16 ];   /* capacity must be a power of two */
static qBSBuffer_t ring;

int main( void ) {
    qUINT8_t byte = 0u;
    unsigned i;

    if( !qBSBuffer_Setup( &ring, storage, sizeof(storage) ) ) {
        (void)printf( "example fail: qBSBuffer_Setup returned qFalse\n" );
        return 1;
    }

    (void)qBSBuffer_Put( &ring, 0x41u );
    (void)qBSBuffer_Put( &ring, 0x42u );
    (void)qBSBuffer_Put( &ring, 0x43u );

    while( qBSBuffer_Get( &ring, &byte ) ) {
        (void)printf( "get: 0x%02X, remaining=%u\n",
                      byte, (unsigned)qBSBuffer_Count( &ring ) );
    }

    for( i = 0u ; i < 20u ; ++i ) {  /* 20 > 16 : exercises the full guard */
        (void)qBSBuffer_Put( &ring, (qUINT8_t)i );
    }
    (void)printf( "full=%d empty=%d count=%u\n",
                  (int)qBSBuffer_IsFull( &ring ),
                  (int)qBSBuffer_Empty( &ring ),
                  (unsigned)qBSBuffer_Count( &ring ) );
    return 0;
}
