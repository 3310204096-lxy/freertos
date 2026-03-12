#include "main.h"
#include "SEGGER_RTT.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "semphr.h"
#include "adc.h"
#include "dma.h"
// 定义信号量
SemaphoreHandle_t adcSemaphore;
HAL_StatusTypeDef status;
#define ADC_BUFFER_SIZE 100
uint16_t adc_buffer[ADC_BUFFER_SIZE];
float j_adc_value;
void adc_collect_task(void *argument)
{
	// 初始化信号量
	adcSemaphore = xSemaphoreCreateBinary();
	if (adcSemaphore == NULL)
	{
		SEGGER_RTT_printf(0, RTT_CTRL_TEXT_RED "Wrong: Failed to create semaphore\r\n");
		// 删除任务
		vTaskDelete(NULL);
	}
	// 占用信号量
	xSemaphoreTake(adcSemaphore, 0);
	status = HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buffer, ADC_BUFFER_SIZE);
	if (status != HAL_OK)
	{
		SEGGER_RTT_printf(0, RTT_CTRL_TEXT_RED "Wrong: ADC start with interrupt failed\r\n");
		vTaskDelete(NULL);
	}
	// 启用中断
	while (1)
	{
			// 处理ADC数据（这里简单英文打印，实际应用中可能需要更复杂的处理）
			SEGGER_RTT_printf(0, RTT_CTRL_TEXT_CYAN "ADC conversion complete, processing data...\r\n");
				//计算平均值
				uint32_t sum = 0;
				for(int j=0; j<ADC_BUFFER_SIZE; j++)				{
					sum += adc_buffer[j];
			}
			uint16_t average = sum / ADC_BUFFER_SIZE;
			j_adc_value = average * 3.3f / 4096.0f;
		osDelay(2);
	}
}
// 中断回调函数
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
	if (hadc->Instance == ADC1)
	{
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}
}
// ADC错误回调函数实现
void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc)
{
	// 检查错误类型
	uint32_t error_code = HAL_ADC_GetError(hadc);

	if (error_code & HAL_ADC_ERROR_OVR)
	{
		SEGGER_RTT_printf(0, "ADC_ovr_FALUT\r\n");
	}

	// 处理其他错误类型
	if (error_code & HAL_ADC_ERROR_DMA)
	{
		SEGGER_RTT_printf(0, "ADC DMA传输错误\r\n");
	}
}