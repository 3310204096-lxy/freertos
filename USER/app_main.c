#include "main.h"
#include "SEGGER_RTT.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "semphr.h"
#include "adc.h"
osThreadId_t printf1TaskHandle;
osThreadId_t printf2TaskHandle;
osThreadId_t adcCollectTaskHandle;
const osThreadAttr_t printf1Task_attributes = {
	.name = "printf1Task",
	.stack_size = 128 * 4,
	.priority = (osPriority_t)osPriorityNormal2,
};
const osThreadAttr_t printf2Task_attributes = {
	.name = "printf2Task",
	.stack_size = 128 * 4,
	.priority = (osPriority_t)osPriorityNormal2,
};
const osThreadAttr_t adcCollectTask_attributes = {
	.name = "adcCollectTask",
	.stack_size = 128 * 4,
	.priority = (osPriority_t)osPriorityNormal1,
};
uint8_t task_id[2] = {1, 2};

void printf_task(void *argument);
void adc_collect_task(void *argument);
void app_main(void *argument)
{
	//	printf1TaskHandle = osThreadNew(printf_task, &task_id[0], &printf1Task_attributes);
	//	printf2TaskHandle = osThreadNew(printf_task, &task_id[1], &printf2Task_attributes);
	adcCollectTaskHandle = osThreadNew(adc_collect_task, NULL, &adcCollectTask_attributes);
	vTaskDelete(NULL);
}
void printf_task(void *argument)
{
	uint8_t id = *(uint8_t *)argument;
	while (1)
	{
		switch (id)
		{
		case 1:
			/* code */
			SEGGER_RTT_printf(0, RTT_CTRL_TEXT_YELLOW "printf_task %d is running\r\n", id);
			break;
		case 2:
			/* code */
			SEGGER_RTT_printf(0, RTT_CTRL_TEXT_GREEN "printf_task %d is running\r\n", id);
			break;
		default:
			break;
		}
		osDelay(2);
	}
}

// 定义信号量
SemaphoreHandle_t adcSemaphore;
HAL_StatusTypeDef status;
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
	status = HAL_ADC_Start_IT(&hadc1);
	if (status != HAL_OK)
	{
		SEGGER_RTT_printf(0, RTT_CTRL_TEXT_RED "Wrong: ADC start with interrupt failed\r\n");
		vTaskDelete(NULL);
	}
	// 启用中断
	while (1)
	{
		// 等待信号量被释放（由中断回调函数释放）
		if (xSemaphoreTake(adcSemaphore, portMAX_DELAY) == pdTRUE)
		{
			// 处理ADC数据（这里简单英文打印，实际应用中可能需要更复杂的处理）
			SEGGER_RTT_printf(0, RTT_CTRL_TEXT_CYAN "ADC conversion complete, processing data...\r\n");
			// 3. 读取转换结果
			uint32_t adc_value = HAL_ADC_GetValue(&hadc1);
			SEGGER_RTT_printf(0, RTT_CTRL_TEXT_CYAN "adc_value: %u\r\n", adc_value);
			// 转换为电压（假设参考电压3.3V，12位分辨率）
			float voltage = adc_value * 3.3f / 4096.0f;
			SEGGER_RTT_printf(0, RTT_CTRL_TEXT_CYAN "voltage: %u mV\r\n", (uint32_t)(voltage * 1000)); // 以mV为单位显示

			// 重新启动ADC转换
			HAL_ADC_Start_IT(&hadc1);
		}
	}
}
// 中断回调函数
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
	if (hadc->Instance == ADC1)
	{
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
		// 释放信号量，通知任务ADC数据已准备好
		xSemaphoreGiveFromISR(adcSemaphore, &xHigherPriorityTaskWoken);
		// 如果释放信号量后有更高优先级的任务被唤醒，立即切换到该任务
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

	if (error_code & HAL_ADC_ERROR_INTERNAL)
	{
		SEGGER_RTT_printf(0, "ADC内部错误\r\n");
	}
}