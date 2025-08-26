/*----------------------------------------------------------------------------
 * Name:    main.c
 * Purpose: HelloBlinky main function
 *----------------------------------------------------------------------------*/

#include "RTE_Components.h"             // Component selection
#include  CMSIS_device_header           // Device header

static void led_init (void)
{
  IO_BANK0->GPIO25_CTRL = 0x00000005; // sio0_25
  PADS_BANK0->GPIO25 = 0x20;          // Pull up enable, fast
  SIO->GPIO_OE_SET = 1u << 25;
}

static int32_t led_On (uint32_t num)
{
  (void)num;

  SIO->GPIO_OUT_SET = 1 << 25;

  return 0;
}

static int32_t led_Off (uint32_t num)
{
  (void)num;

  SIO->GPIO_OUT_CLR = 1<< 25;

  return 0;
}



/*----------------------------------------------------------------------------
  Main function
 *----------------------------------------------------------------------------*/
int main (void)
{
  uint32_t i;

	led_init ();


  while (1) {
    led_On(1u);
    for (i = 0; i < 0x100000; i++) __NOP();
    led_Off(1u);
    for (i = 0; i < 0x100000; i++) __NOP();
  }
}
