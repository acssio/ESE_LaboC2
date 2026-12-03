#include "stm32f7xx.h"                  // Device header
#include "stm32f7xx_hal.h"              // Device:STM32Cube HAL:Common
#include <stdint.h>
#include <stdio.h>

// For System Tick
#define SYSTICK_LOAD (SystemCoreClock/1000000U)
#define SYSTICK_DELAY_CALIB (SYSTICK_LOAD >> 1)

// User Define 
#define PRINT_TIME_MS 1000 // Each 1s, the system printf

void SystemClock_Config(void);

// Global Variable
uint32_t iCounter = 0;
uint32_t totalCounter = 0;

// Function to increment ticks
void SysTick_Handler(void) // Default function is WEAK
{
	HAL_IncTick();
}


// Interrupt I2 handler
void EXTI2_IRQHandler(void)
{
	HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_2); // Clear IRQ flag and call callback fct
}

// Interrupt Callback
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin == GPIO_PIN_2){
		totalCounter ++;
	}
}

void init() {
	GPIO_InitTypeDef GPIO_InitStruct;
	
	__HAL_RCC_GPIOI_CLK_ENABLE();
	
	// Pin struct to initialise I2
	GPIO_InitStruct.Pin = GPIO_PIN_2;
	GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		
	HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);
	HAL_NVIC_SetPriority(EXTI2_IRQn,1,1);
	HAL_NVIC_EnableIRQ(EXTI2_IRQn);
}

int main(){
	// Initialise the peripherals
	HAL_Init();
  SystemClock_Config();
	init();
	
	uint32_t lastTick = 0; // Get the lastTick to count 1 sec
	uint32_t freq = 0;
	
	while(1){
		if(HAL_GetTick()-lastTick >= PRINT_TIME_MS){
			lastTick = HAL_GetTick();
			freq = totalCounter - iCounter;
			
			printf("counter : %d   frequency : %d \n", totalCounter, freq);
			iCounter = totalCounter;
		}
	}
	return 0;
}