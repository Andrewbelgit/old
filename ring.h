#pragma once
#include <stdint.h>
#include <stdbool.h>
#define SIZE 256u
typedef struct { uint8_t data[SIZE]; volatile uint16_t head,tail; } Ring;
void ring_init(Ring *r);
bool ring_empty(const Ring *r);
bool ring_full(const Ring *r);
bool ring_push(Ring *r,uint8_t b);
bool ring_pop(Ring *r,uint8_t *b);
