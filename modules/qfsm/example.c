/* qfsm standalone check - COMPILE/LINK LEVEL ONLY.
 * The engine functions in qfsm.c are driven from the kernel task machinery
 * (qOS_Add_StateMachineTask in the full kernel package), so a standalone
 * binary cannot run a machine. This example only proves the module compiles
 * and links with its dependency set, and that user state callbacks type-match.
 *
 * Build: gcc -std=c99 -I. qfsm.c qqueues.c qcritical.c qstimers.c qclock.c example.c -o example
 */
#include "qfsm.h"
#include <stdio.h>

static qSM_Status_t MyState( qSM_Handler_t h ) {
    (void)h;
    return qSM_STATUS_EXIT_SUCCESS;
}

int main( void ) {
    qSM_StateCallback_t cb = MyState;
    (void)cb;
    (void)printf( "qfsm: compile/link check ok; runtime requires the kernel task driver\n" );
    return 0;
}
