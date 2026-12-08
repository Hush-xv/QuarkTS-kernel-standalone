/* qedgecheck standalone check (qconfig.h must keep Q_EDGE_CHECK_IOGROUPS == 1).
 * Build: gcc -std=c99 -I. qedgecheck.c qclock.c example.c -o example
 */
#include "qedgecheck.h"
#include <stdio.h>

static volatile qUINT32_t fakeReg = 0u;

/* reader the module uses to sample the emulated register */
static qBool_t BSP_ReadReg( const void *p, qBool_t pin ) {
    return (qBool_t)( ( *(const volatile qUINT32_t *)p >> pin ) & 1u );
}

int main( void ) {
    qEdgeCheck_t edgeCheck;
    qEdgeCheck_IONode_t node;
    unsigned i;
    qBool_t afterHigh, afterLow;

    if( !qEdgeCheck_Setup( &edgeCheck, BSP_ReadReg, (qClock_t)1 ) ) {
        (void)printf( "qedgecheck fail: Setup returned qFalse\n" );
        return 1;
    }
    if( !qEdgeCheck_Add_Node( &edgeCheck, &node, (void*)&fakeReg, (qBool_t)0 ) ) {
        (void)printf( "qedgecheck fail: Add_Node returned qFalse\n" );
        return 2;
    }

    /* one Update() drives one state-machine step: Check -> Wait -> Update */
    fakeReg = 1u;  /* pin goes high */
    for( i = 0u; i < 3u; ++i ) {
        qClock_SysTick();
        (void)qEdgeCheck_Update( &edgeCheck );
    }
    afterHigh = qEdgeCheck_Get_NodeStatus( &node );

    fakeReg = 0u;  /* pin goes low */
    for( i = 0u; i < 3u; ++i ) {
        qClock_SysTick();
        (void)qEdgeCheck_Update( &edgeCheck );
    }
    afterLow = qEdgeCheck_Get_NodeStatus( &node );

    /* status values are qRising(0x03)/qFalling(0x04)/qUnknown(0xFF), NOT qTrue/qFalse */
    (void)printf( "after high pulse status=%d (qRising=%d)\n",
                  (int)afterHigh, (int)qRising );
    (void)printf( "after low pulse status=%d (qFalling=%d)\n",
                  (int)afterLow, (int)qFalling );

    return ( ( afterHigh == qRising ) && ( afterLow == qFalling ) ) ? 0 : 3;
}
