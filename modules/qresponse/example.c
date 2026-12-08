/* qresponse standalone check.
 * Simulates an "OK" response arriving char-by-char from a serial ISR.
 * NOTE the polling sequence: 1) Received() arms the pattern (returns qFalse),
 * 2) ISRHandler() feeds the chars, 3) Received() again reports the result.
 * Build: gcc -std=c99 -I. qresponse.c qstimers.c qclock.c qioutils.c example.c -o example
 */
#include "qresponse.h"
#include <stdio.h>

static char rxBuffer[ 64 ];

int main( void ) {
    qResponse_t resp;
    qBool_t got;

    if( !qResponse_Setup( &resp, rxBuffer, sizeof( rxBuffer ) ) ) {
        (void)printf( "qresponse fail: Setup returned qFalse\n" );
        return 1;
    }

    /* 1) arm the expected pattern */
    (void)qResponse_Received( &resp, "OK", 2u );

    /* 2) chars delivered by the ISR */
    (void)qResponse_ISRHandler( &resp, 'O' );
    (void)qResponse_ISRHandler( &resp, 'K' );

    /* 3) poll: after a match this call resets the handler and returns qTrue */
    got = qResponse_Received( &resp, "OK", 2u );
    (void)printf( "pattern \"OK\" %s\n", ( got == qTrue ) ? "received" : "NOT received" );

    return ( got == qTrue ) ? 0 : 2;
}
