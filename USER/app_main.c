#include "main.h"
#include "SEGGER_RTT.h"
void printf_task(void *argument)
{
	
  for(;;)
	{
		SEGGER_RTT_printf(0, RTT_CTRL_TEXT_YELLOW"hello world RTT\r\n");
	  osDelay(2);
	}
}