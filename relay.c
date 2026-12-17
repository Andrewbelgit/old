#include "main.h"
#include "usart.h"
// Fixed-length batch: send exactly N bytes without CR/LF.
#ifndef N
#define N 10
#endif
void relay_init(void) {}
void relay_step(void) {
 uint8_t b[N], r[N];
 if(HAL_UART_Receive(&huart1,b,N,HAL_MAX_DELAY)!=HAL_OK) return;
 // Loopback RX must be serviced during TX: alternate one byte at a time.
 for(unsigned i=0;i<N;i++) {
  if(HAL_UART_Transmit(&huart2,&b[i],1,100)!=HAL_OK) return;
  if(HAL_UART_Receive(&huart2,&r[i],1,100)!=HAL_OK) return;
 }
 HAL_UART_Transmit(&huart1,r,N,100);
}
