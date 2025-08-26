#include "rp2350.h"

#define CPU_CLK_SPEED 1000000

/*------------------------------------------------------------------------------
  Initialize DWT Cycle counter
*------------------------------------------------------------------------------*/
void timer_config(void) {
#if (defined (__CM_CMSIS_VERSION_MAIN) && (__CM_CMSIS_VERSION_MAIN>5))
  DCB->DEMCR  |= DCB_DEMCR_TRCENA_Msk; // Enable DWT
#else
  CoreDebug->DEMCR  |= CoreDebug_DEMCR_TRCENA_Msk; // Enable DWT
#endif
  DWT->CYCCNT  = 0;
  DWT->CTRL   |= DWT_CTRL_CYCCNTENA_Msk;  // Enable Cycle Counter  
  return;  
}


unsigned long get_100Hz_value(void)
{
  return (DWT->CYCCNT/(CPU_CLK_SPEED/100)); // 100 Hz value
}

