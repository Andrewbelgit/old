#include "main.h"
#include "usart.h"
#include "ring.h"
static Ring q[2];
static uint8_t rx[2], tx[2];
static volatile uint8_t busy[2];
volatile uint32_t dropped[2], errors[2];
void relay_init(void) {
 ring_init(&q[0]); ring_init(&q[1]);
 HAL_UART_Receive_IT(&huart1,&rx[0],1);
 HAL_UART_Receive_IT(&huart2,&rx[1],1);
}
void relay_step(void) {
 UART_HandleTypeDef *u[2]={&huart1,&huart2};
 for(unsigned i=0;i<2;i++) {
  uint32_t mask=__get_PRIMASK(); __disable_irq();
  if(!busy[i] && !ring_empty(&q[i])) {
   tx[i]=q[i].data[q[i].tail]; busy[i]=1;
   if(HAL_UART_Transmit_IT(u[i],&tx[i],1)==HAL_OK) {uint8_t discard; ring_pop(&q[i],&discard);} else busy[i]=0;
  }
  __set_PRIMASK(mask);
 }
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *h) {
 unsigned i=h==&huart1?0:1;
 if(!ring_push(&q[1-i],rx[i])) dropped[1-i]++;
 HAL_UART_Receive_IT(h,&rx[i],1);
}
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *h) {busy[h==&huart1?0:1]=0;}
void HAL_UART_ErrorCallback(UART_HandleTypeDef *h) {unsigned i=h==&huart1?0:1; errors[i]++; HAL_UART_Receive_IT(h,&rx[i],1);}
