/* qcritical standalone check.
 * On x86 the BSP stubs just emulate the interrupt-mask save/restore.
 * Build: gcc -std=c99 -I. qcritical.c example.c -o example
 */
#include "qcritical.h"
#include <stdio.h>

static unsigned protected = 0u;

static qUINT32_t BSP_InterruptDisabler( void ) {
    return 1u;  /* emulated saved mask */
}
static void BSP_InterruptRestorer( qUINT32_t savedMask ) {
    (void)savedMask;
}

int main( void ) {
    if( !qCritical_SetInterruptsED( BSP_InterruptRestorer, BSP_InterruptDisabler ) ) {
        (void)printf( "qcritical fail: SetInterruptsED returned qFalse\n" );
        return 1;
    }
    qCritical_Enter();
    protected++;
    qCritical_Exit();
    (void)printf( "protected section executed, value=%u\n", protected );

    return ( protected == 1u ) ? 0 : 2;
}
