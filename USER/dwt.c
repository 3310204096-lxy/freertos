#include "dwt_timer.h"
    /*
    **********************************************************************
    *         ??????????
    **********************************************************************
    */
    /*
    ?Cortex-M????????DWT(Data Watchpoint and Trace),
    ??????32??????CYCCNT,??????????,
    ?????????????,?????????:
    59.6523s=2?32??/72000000
    25.5652s=2?32??/168000000
    (???????72M,???????????1/72M???13.8ns)
    ?CYCCNT????,??0?????????
    ??CYCCNT???????:
    1????DWT??,????????????DEMCR??24??,?1??
    2???CYCCNT?????,??0
    3???CYCCNT???,???DWT_CTRL(???????DWT_CR)??0??,?1??
    */
#define  DWT_CR      *(__IO uint32_t *)0xE0001000   //< 0xE0001000 DWT_CTRL RW The Debug Watchpoint and Trace (DWT) unit
#define  DWT_CYCCNT  *(__IO uint32_t *)0xE0001004   //< 0xE0001004 DWT_CYCCNT RW Cycle Count register, 
#define  DEM_CR      *(__IO uint32_t *)0xE000EDFC   //< 0xE000EDFC DEMCR RW Debug Exception and Monitor Control Register.
#define  DEM_CR_TRCENA                   (1 << 24)  // DEMCR?DWT???
#define  DWT_CR_CYCCNTENA                (1 <<  0)  // DWT?SYCCNT???

__IO static uint32_t g_Initialized = 0; // ??????
__IO static uint32_t g_Timestamp_us = 0;
__IO static uint32_t g_SysClock = 0; // ????
__IO static uint32_t g_UsCNT = 0;    // 1us??????

/*****************************************************************************************************
* describe: ??????
* input parameter:?
* output parameter: ?
* retval: ?????,?DWT_CYCCNT?????
* note:???????,???????
*****************************************************************************************************/
HAL_StatusTypeDef DWT_Timer_Init(void)
{
    DEM_CR |= (uint32_t)DEM_CR_TRCENA;         // ??DWT??
    DWT_CYCCNT = (uint32_t)0u;                 // DWT CYCCNT????0
    DWT_CR |= (uint32_t)DWT_CR_CYCCNTENA;      // ??Cortex-M DWT CYCCNT???
    g_SysClock = HAL_RCC_GetSysClockFreq();    // ????????
    g_UsCNT = g_SysClock / 1000000U;           // ??1us??????(MCU?us????,??F4?168000000 / 1000000 = 168)
    g_Initialized = 1;                         // ?????
    return HAL_OK;
}
/*****************************************************************************************************
* describe: ???????
* input parameter:?
* output parameter: ?
* retval: ?????,?DWT_CYCCNT?????
* note:
*****************************************************************************************************/
uint32_t DWT_Get_CNT(void)
{
    return (uint32_t)DWT_CYCCNT;
}

/*****************************************************************************************************
* describe: ????????
* input parameter:?
* output parameter: ?
* retval: ??????
* note:
*****************************************************************************************************/
uint32_t DWT_Get_System_Clock_Freq(void)
{
    return g_SysClock;
}
/*****************************************************************************************************
* describe: ??1us??????
* input parameter:?
* output parameter: ?
* retval:
* note:
*****************************************************************************************************/
uint32_t DWT_Get_UsCNT(void)
{
    return g_UsCNT;
}

/*****************************************************************************************************
* describe: ??CPU???????????,32????
* input parameter:
@us -> ?????,??1us
* output parameter: ?
* note:
*****************************************************************************************************/
void DWT_Delay_us(uint32_t us)
{
    uint32_t ticks = 0,told = 0,tnow = 0,tcnt = 0;
    if(0 == g_Initialized)  DWT_Timer_Init();  // ?????????,??????
    
    ticks = us * DWT_Get_UsCNT(); // ????????
    told = DWT_Get_CNT();  // ??????????
    while(1){
        tnow = DWT_Get_CNT();  // ?????
        if(tnow != told){
            /* ????? */
            if(tnow > told){
               tcnt += tnow - told;
            }else{  // ?????
               tcnt += 0xFFFFFFFF - told + tnow;
            }
            
            if(tcnt >= ticks)  break;  // ????/????????,???

            told = tnow;  // ?????
        }
    }
}

/*****************************************************************************************************
* describe:??us?????,?????????4294.967?,?71.58?)
* input parameter:?
* output parameter: ?
* note:
STM32F103(72 MHz) ? DWT ????????? 59.7 ??
STM32F407(168 MHz) ? DWT ????????? 25.56 ??
*****************************************************************************************************/
uint32_t DWT_Get_Microsecond(void)
{
    uint32_t tnow = DWT_Get_CNT(); // ???????
    uint32_t us = DWT_Get_UsCNT();
    uint32_t tus = 0;
    static uint32_t told = 0,tcnt = 0;
    if(0 == g_Initialized)  DWT_Timer_Init();  // ?????????,??????
    
    if(told != tnow){ // ?????
        if(tnow > told) 
            tcnt += tnow - told;
        else
            tcnt += 0xFFFFFFFF - told + tnow; // ???????
        told = tnow; // ????
        tus = tcnt / us; // ??????us
        if(tus > 0){
            g_Timestamp_us += tus; // ??us
            tcnt -= tus * us; // ??us
        }
    }
    return g_Timestamp_us;
}




