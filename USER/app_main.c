#include "main.h"
#include "SEGGER_RTT.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "semphr.h"
#include "app_adc.h"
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
void app_main(void *argument)
{
	printf1TaskHandle = osThreadNew(printf_task, &task_id[0], &printf1Task_attributes);
	printf2TaskHandle = osThreadNew(printf_task, &task_id[1], &printf2Task_attributes);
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
