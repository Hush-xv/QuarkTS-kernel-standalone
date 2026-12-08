/* qcoroutine standalone check.
 * The coroutine suspends inside qCR_Delay() and resumes from the driver loop;
 * delay timing comes from the qclock tick, so tick and stimer are linked in.
 * Build: gcc -std=c99 -I. qcoroutine.c qstimers.c qclock.c example.c -o example
 */
#include "qcoroutine.h"
#include <stdio.h>

static unsigned done = 0u;

static void MyCoroutine( void ) {
    qCR_Begin;
    (void)printf( "coroutine: step 1\n" );
    qCR_Delay( (qTime_t)2.0 );  /* suspend for 2 ticks */
    (void)printf( "coroutine: step 2 (resumed after delay)\n" );
    done = 1u;
    qCR_End;
}

int main( void ) {
    unsigned loops;

    if( !qClock_SetTimeBase( (qTimingBase_t)1.0 ) ) {
        (void)printf( "qcoroutine fail: SetTimeBase returned qFalse\n" );
        return 1;
    }
    for( loops = 0u; ( loops < 10u ) && ( done == 0u ); ++loops ) {
        MyCoroutine();  /* re-entered every loop until it completes */
        qClock_SysTick();
    }
    (void)printf( "coroutine completed after %u driver loops\n", loops );

    return ( done == 1u ) ? 0 : 2;
}
