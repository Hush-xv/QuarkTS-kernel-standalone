/* QuarkTS kernel smoke test - x86 console build.
 * Verifies that the extracted kernel compiles, boots and schedules a task.
 */
#include "QuarkTS.h"
#include <stdio.h>

static unsigned runs = 0;

static void IdleCallback( qEvent_t e ) {
    (void)e;
    qClock_SysTick(); /* software tick: no timer ISR on x86 host */
}

static void BlinkTask( qEvent_t e ) {
    (void)e;
    runs++;
    if( runs == 10u ) {
        (void)qOS_Scheduler_Release(); /* leave qOS_Run() */
    }
}

int main( void ) {
    qTask_t blinkTask;

    if( !qOS_Setup( NULL, 0.001, IdleCallback, NULL ) ) {
        (void)printf( "smoke fail: qOS_Setup returned qFalse\n" );
        return 1;
    }
    if( !qOS_Add_Task( &blinkTask, BlinkTask, 1, 0.05, 10, qEnabled, NULL ) ) {
        (void)printf( "smoke fail: qOS_Add_Task returned qFalse\n" );
        return 2;
    }
    qOS_Run();
    (void)printf( "smoke ok: task executed %u times\n", runs );
    return ( runs == 10u ) ? 0 : 3;
}
