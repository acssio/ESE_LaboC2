#include "stm32f7xx.h"                  // Device header
#include "stm32f7xx_hal.h"              // Device:STM32Cube HAL:Common
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "stm32f7xx_hal_rtc.h"
#include "clock_216.h"

// For System Tick
#define SYSTICK_LOAD (SystemCoreClock/1000000U)
#define SYSTICK_DELAY_CALIB (SYSTICK_LOAD >> 1)

// User Define 
#define PRINT_TIME_MS 1000 // Each 1s, the system printf

void SystemClock_Config(void);

// Private Variable
uint32_t iCounter = 0;
uint32_t totalCounter = 0;
RTC_HandleTypeDef myrtc;
RTC_TimeTypeDef currentTime;
RTC_DateTypeDef currentDate;

bool flagRTC = false; //  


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


// RTC Alarm IRQ Handler
void RTC_Alarm_IRQHandler(void)
{
	HAL_RTC_AlarmIRQHandler(&myrtc); // Clear irq flag and callback
}

// Interrupt Callback
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin == GPIO_PIN_2){
		totalCounter ++;
	}
}

// RTC Callback
void HAL_RTC_AlarmAEventCallback(RTC_HandleTypeDef *hrtc){
	flagRTC = true;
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

void rtcInit() {
	
	HAL_PWR_EnableBkUpAccess();
	__HAL_RCC_RTC_CONFIG(RCC_RTCCLKSOURCE_LSE);
	__HAL_RCC_LSE_CONFIG(RCC_LSE_ON);
	__HAL_RCC_RTC_ENABLE();
	
	
	myrtc.Instance = RTC;
	myrtc.Init.AsynchPrediv = 127;
	myrtc.Init.SynchPrediv = 255;
	myrtc.Init.HourFormat = RTC_HOURFORMAT_24;
	myrtc.Init.OutPut = RTC_OUTPUT_TYPE_PUSHPULL;
	
	HAL_RTC_Init(&myrtc);
	
	// For the RTC Interrupt
	HAL_NVIC_SetPriority(RTC_Alarm_IRQn,7,7);
	HAL_NVIC_EnableIRQ(RTC_Alarm_IRQn);
	
	
	// Define RTC Date and time
	RTC_TimeTypeDef ourTime;
	ourTime.Hours = 14;
	ourTime.Minutes = 55;
	
	RTC_DateTypeDef rsDate;
	rsDate.Date = 3;
	rsDate.Month = 12;
	rsDate.Year = 26;

	HAL_RTC_SetTime(&myrtc,&ourTime, FORMAT_BIN);
	HAL_RTC_SetDate(&myrtc, &rsDate, FORMAT_BIN);
	
	// Set an alarm to trigger an interrupt
	RTC_AlarmTypeDef ourAlarm;
	ourAlarm.Alarm = RTC_ALARM_A;
	ourAlarm.AlarmMask = RTC_ALARMMASK_ALL;
	HAL_RTC_SetAlarm_IT(&myrtc, &ourAlarm, FORMAT_BIN);
}

int main(){
	// Initialise the peripherals
	RTC_DateTypeDef rsDate;
	HAL_Init();
  SystemClock_Config();
	init();
	rtcInit();
	
	uint32_t lastTick = 0; // Get the lastTick to count 1 sec
	uint32_t freq = 0;
	
	while(1){
		//if(HAL_GetTick()-lastTick >= PRINT_TIME_MS){
		if(flagRTC){
			flagRTC = false;
			
			lastTick = HAL_GetTick();
			freq = totalCounter - iCounter;
			
			printf("counter : %d   frequency : %d \n", totalCounter, freq);
			iCounter = totalCounter;
			
			RTC_TimeTypeDef sTime;
			HAL_RTC_GetTime(&myrtc,&sTime,RTC_HOURFORMAT12_AM);
			HAL_RTC_GetDate(&myrtc,&rsDate,RTC_FORMAT_BIN);
			printf("TIME : %02d:%02d:%02d \n", sTime.Hours,sTime.Minutes,sTime.Seconds);
			
		}
	}
	return 0;
}