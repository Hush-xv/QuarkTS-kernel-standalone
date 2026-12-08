/* qstimers standalone check.
 * Build: gcc -std=c99 -I. qstimers.c qclock.c example.c -o example
 */
#include "qstimers.h"
#include <stdio.h>

int main( void ) {
    qSTimer_t timer;
    unsigned ticks = 0u;

    if( !qClock_SetTimeBase( (qTimingBase_t)1.0 ) ) {
        (void)printf( "qstimers fail: SetTimeBase returned qFalse\n" );
        return 1;
    }
    if( !qSTimer_Set( &timer, (qTime_t)2.0 ) ) {  /* 2 ticks deadline */
        (void)printf( "qstimers fail: STimer_Set returned qFalse\n" );
        return 2;
    }
    while( ( ticks < 10u ) && ( !qSTimer_Expired( &timer ) ) ) {
        qClock_SysTick();
        ticks++;
    }
    (void)printf( "timer expired after %u SysTick calls (status=%d)\n",
                  ticks, (int)qSTimer_Status( &timer ) );

    return ( ticks == 2u ) ? 0 : 3;
}
