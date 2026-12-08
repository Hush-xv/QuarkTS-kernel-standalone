/* qatcli standalone check.
 * Registers one command ("TEST") and executes it through qATCLI_Exec().
 * Build: gcc -std=c99 -I. qatcli.c qioutils.c example.c -o example
 */
#include "qatcli.h"
#include <stdio.h>

static char inBuf[ 64 ];
static char outBuf[ 64 ];
static qATCLI_Command_t testCmd;

static void CLI_PutChar( void *arg, const char c ) {
    (void)arg;
    (void)putchar( (int)c );
}

static qATCLI_Response_t Test_Callback( qATCLI_Handler_t h ) {
    (void)h;
    return qATCLI_OK;
}

int main( void ) {
    qATCLI_t cli;
    char cmdLine[] = "TEST";
    qATCLI_Response_t result;

    if( !qATCLI_Setup( &cli, CLI_PutChar, inBuf, sizeof( inBuf ), outBuf, sizeof( outBuf ) ) ) {
        (void)printf( "qatcli fail: Setup returned qFalse\n" );
        return 1;
    }
    if( !qATCLI_CmdSubscribe( &cli, &testCmd, "TEST", Test_Callback, (qATCLI_Options_t)0u, NULL ) ) {
        (void)printf( "qatcli fail: CmdSubscribe returned qFalse\n" );
        return 2;
    }
    result = qATCLI_Exec( &cli, cmdLine );
    (void)printf( "\nExec returned %d (qATCLI_OK=%d)\n", (int)result, (int)qATCLI_OK );

    return ( result == qATCLI_OK ) ? 0 : 3;
}
