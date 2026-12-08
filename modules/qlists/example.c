/* qlists standalone check.
 * Build: gcc -std=c99 -I. qlists.c example.c -o example
 */
#include "qlists.h"
#include <stdio.h>

typedef struct {
    qList_Node_t node;   /* must be embedded to link the node */
    int v;
} Item_t;

int main( void ) {
    qList_t list;
    Item_t a, b, c;
    qBool_t ok;

    a.v = 1; b.v = 2; c.v = 3;

    ok = qList_Initialize( &list );
    (void)printf( "initialize: %d\n", (int)ok );

    (void)qList_Insert( &list, &a.node, QLIST_AT_BACK );
    (void)qList_Insert( &list, &b.node, QLIST_AT_BACK );
    (void)qList_Insert( &list, &c.node, QLIST_AT_BACK );
    (void)printf( "length after 3 inserts: %u\n", (unsigned)qList_Length( &list ) );

    ok = qList_IsMember( &list, &b.node );
    (void)printf( "b is member: %d\n", (int)ok );
    if( !ok ) return 2;

    (void)qList_RemoveItself( &b.node );
    (void)printf( "length after remove: %u\n", (unsigned)qList_Length( &list ) );
    (void)printf( "empty before purge: %d\n", (int)qList_IsEmpty( &list ) );

    return ( qList_Length( &list ) == 2u ) ? 0 : 3;
}
