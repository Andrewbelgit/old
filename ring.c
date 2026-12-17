#include "ring.h"
static uint16_t next(uint16_t i){return (i+1u)&(SIZE-1u);}
void ring_init(Ring *r){r->head=r->tail=0;}
bool ring_empty(const Ring *r){return r->head==r->tail;}
bool ring_full(const Ring *r){return next(r->head)==r->tail;}
bool ring_push(Ring *r,uint8_t b){if(ring_full(r))return false;r->data[r->head]=b;r->head=next(r->head);return true;}
bool ring_pop(Ring *r,uint8_t *b){if(ring_empty(r))return false;*b=r->data[r->tail];r->tail=next(r->tail);return true;}
