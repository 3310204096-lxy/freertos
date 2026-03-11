#include "main.h"
#include "SEGGER_RTT.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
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
//	adcCollectTaskHandle = osThreadNew(adc_collect_task, NULL, &adcCollectTask_attributes);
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
float voltage;
void adc_collect_task(void *argument)
{
	// adc采样启动
	uint32_t adc_value;

	// 1. 启动转换
	HAL_StatusTypeDef status = HAL_ADC_Start(&hadc1);
	if (status != HAL_OK)
	{
		Error_Handler();
	}

	// 2. 轮询等待转换完成（等待最多100ms）
	status = HAL_ADC_PollForConversion(&hadc1, 100);
	if (status == HAL_OK)
	{
		// 3. 读取转换结果
		adc_value = HAL_ADC_GetValue(&hadc1);
		SEGGER_RTT_printf(0, RTT_CTRL_TEXT_CYAN "adc_value: %u\r\n", adc_value);

		// 转换为电压（假设参考电压3.3V，12位分辨率）
		voltage = adc_value * 3.3f / 4096.0f;
		SEGGER_RTT_printf(0, RTT_CTRL_TEXT_CYAN "voltage: %u V\r\n", voltage);
	}
	else if (status == HAL_TIMEOUT)
	{
		SEGGER_RTT_printf(0, RTT_CTRL_TEXT_RED "错误：ADC转换超时！\r\n");
	}
	else
	{
		SEGGER_RTT_printf(0, RTT_CTRL_TEXT_RED "错误：ADC转换失败！\r\n");
	}
	while (1)
	{
		osDelay(100);
	}
}