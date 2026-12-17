#include "main.h"
#include "usart.h"
static uint8_t rx[2], tx[2];
static volatile uint8_t busy[2];
volatile uint32_t dropped[2];
void relay_init(void) {
 HAL_UART_Receive_IT(&huart1,&rx[0],1);
 HAL_UART_Receive_IT(&huart2,&rx[1],1);
}
void relay_step(void) {}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *h) {
 unsigned i=h==&huart1?0:1, j=1-i;
 UART_HandleTypeDef *out=i==0?&huart2:&huart1;
 if(!busy[j]) { tx[j]=rx[i]; busy[j]=1;
  if(HAL_UART_Transmit_IT(out,&tx[j],1)!=HAL_OK) {busy[j]=0; dropped[j]++;}
 } else dropped[j]++;
 HAL_UART_Receive_IT(h,&rx[i],1);
}
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *h) {busy[h==&huart1?0:1]=0;}
void HAL_UART_ErrorCallback(UART_HandleTypeDef *h) {unsigned i=h==&huart1?0:1; HAL_UART_Receive_IT(h,&rx[i],1);}
