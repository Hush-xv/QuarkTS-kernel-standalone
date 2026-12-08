/* qioutils standalone check.
 * Build: gcc -std=c99 -I. qioutils.c example.c -o example
 */
#include "qioutils.h"
#include <stdio.h>

int main( void ) {
    char dst[ 16 ];
    qUINT16_t word = 0x1234u;
    qUINT16_t swapped = 0x3412u;
    int endian;

    if( qIOUtil_StrlCpy( dst, "quarkts", sizeof( dst ) ) != 7u ) {
        (void)printf( "qioutils fail: StrlCpy length mismatch\n" );
        return 1;
    }
    (void)printf( "StrlCpy: \"%s\", StrLen=%u\n", dst, (unsigned)qIOUtil_StrLen( dst ) );

    endian = (int)qIOUtil_CheckEndianness();
    (void)printf( "big-endian=%d\n", endian );

    (void)qIOUtil_SwapBytes( &word, 2u );
    (void)printf( "SwapBytes: 0x1234 -> 0x%04X\n", (unsigned)word );

    return ( ( qIOUtil_StrLen( dst ) == 7u ) && ( word == swapped ) ) ? 0 : 2;
}
