/* qmemmang standalone check (qconfig.h must keep Q_MEMORY_MANAGER == 1).
 * Build: gcc -std=c99 -I. qmemmang.c example.c -o example
 */
#include "qmemmang.h"
#include <stdio.h>

static qUINT8_t poolArea[ 128 ];

int main( void ) {
    qMemMang_Pool_t pool;
    void *block;
    size_t before;

    if( !qMemMang_Pool_Setup( &pool, poolArea, sizeof( poolArea ) ) ) {
        (void)printf( "qmemmang fail: Pool_Setup returned qFalse\n" );
        return 1;
    }
    if( !qMemMang_Pool_Select( &pool ) ) {
        (void)printf( "qmemmang fail: Pool_Select returned qFalse\n" );
        return 2;
    }
    before = qMemMang_Get_FreeSize( &pool );
    block = qMalloc( 16u );
    (void)printf( "alloc 16 bytes: ptr=%s, free %u -> %u\n",
                  ( block != NULL ) ? "ok" : "NULL",
                  (unsigned)before, (unsigned)qMemMang_Get_FreeSize( &pool ) );
    if( block == NULL ) return 3;

    qFree( block );
    (void)printf( "free done, free size restored: %u\n",
                  (unsigned)qMemMang_Get_FreeSize( &pool ) );

    return ( qMemMang_Get_FreeSize( &pool ) == before ) ? 0 : 4;
}
