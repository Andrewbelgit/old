#include "ring.h"
#include <assert.h>
int main(void){Ring r; uint8_t b; ring_init(&r); assert(ring_empty(&r)); for(int round=0;round<10;round++){for(int i=0;i<255;i++)assert(ring_push(&r,(uint8_t)i));assert(ring_full(&r));assert(!ring_push(&r,0));for(int i=0;i<255;i++){assert(ring_pop(&r,&b));assert(b==(uint8_t)i);}assert(!ring_pop(&r,&b));}return 0;}
