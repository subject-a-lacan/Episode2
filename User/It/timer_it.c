#include "ti_msp_dl_config.h"
#include "../Status/status.h"

volatile uint32_t sys_tick_ms = 0;

void TASK_INST_IRQHandler(void)
{
    switch (DL_TimerA_getPendingInterrupt(TASK_INST))
    {
    case DL_TIMERA_IIDX_ZERO:
        sys_tick_ms += 8;
        status.state.time += status.state.T;
        update_status(&status);
        break;
    default:
        break;
    }
}

uint32_t get_tick_ms(void)
{
    return sys_tick_ms;
}
