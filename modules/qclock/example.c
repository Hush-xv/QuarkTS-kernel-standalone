/* qclock standalone check.
 * Build: gcc -std=c99 -I. qclock.c example.c -o example
 */
#include "qclock.h"
#include <stdio.h>

int main( void ) {
    qClock_t tick;

    /* time base 1.0 s/tick: every qClock_SysTick() call adds one tick */
    if( !qClock_SetTimeBase( (qTimingBase_t)1.0 ) ) {
        (void)printf( "qclock fail: SetTimeBase returned qFalse\n" );
        return 1;
    }

    qClock_SysTick();
    qClock_SysTick();
    qClock_SysTick();

    tick = qClock_GetTick();
    (void)printf( "tick after 3 SysTick calls: %lu\n", (unsigned long)tick );
    (void)printf( "2.0s expressed in ticks: %lu\n",
                  (unsigned long)qClock_Convert2Clock( (qTime_t)2.0 ) );

    return ( tick == (qClock_t)3 ) ? 0 : 2;
}
