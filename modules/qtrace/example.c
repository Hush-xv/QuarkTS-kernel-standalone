/* qtrace standalone check (qconfig.h must keep Q_TRACE_VARIABLES == 1).
 * Build: gcc -std=c99 -I. qtrace.c qioutils.c example.c -o example
 */
#include "qtrace.h"
#include <stdio.h>

static void BSP_PutChar( void *arg, const char c ) {
    (void)arg;
    (void)putchar( (int)c );
}

int main( void ) {
    qTrace_Set_OutputFcn( BSP_PutChar );

    qDebug_Message( "hello from qtrace" );
    (void)putchar( (int)'\n' );
    qDebug_Decimal( 42 );
    (void)putchar( (int)'\n' );
    qDebug_Hexadecimal( 255 );
    (void)putchar( (int)'\n' );

    return 0;
}
