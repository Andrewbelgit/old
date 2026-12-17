#include "main.h"
#include "usart.h"
void relay_init(void) {}
void relay_step(void) {
 uint8_t b;
 if(HAL_UART_Receive(&huart1,&b,1,HAL_MAX_DELAY)!=HAL_OK) return;
 if(HAL_UART_Transmit(&huart2,&b,1,HAL_MAX_DELAY)!=HAL_OK) return;
 if(HAL_UART_Receive(&huart2,&b,1,HAL_MAX_DELAY)!=HAL_OK) return;
 HAL_UART_Transmit(&huart1,&b,1,HAL_MAX_DELAY);
}
