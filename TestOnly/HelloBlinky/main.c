/*----------------------------------------------------------------------------
 * Name:    main.c
 * Purpose: HelloBlinky main function
 *----------------------------------------------------------------------------*/

#include <stdio.h>

#include "RTE_Components.h"             // Component selection
#include  CMSIS_device_header           // Device header

extern int stdout_putchar (int ch);


static void uart_init (void)
{
  IO_BANK0->GPIO0_CTRL = 0x00000002; // UART0_TX
  IO_BANK0->GPIO1_CTRL = 0x00000002; // UART0_RX
  PADS_BANK0->GPIO0 = 0x09;          // Pull up enable, fast
  PADS_BANK0->GPIO1 = 0x49;          // Input enable, Pull up enable, fast
//CLOCKS->CLK_GPOUT0_CTRL = (1 << 28) | (1 << 11) | (0xC << 5); // Enable, peripheral clock

  // Deassert Reset
  RESETS->RESET |=  (1u << 26);
  RESETS->RESET &= ~(1u << 26);
  while ((RESETS->RESET_DONE & (1u << 26)) == 0) __NOP();

#ifdef USB_PLL
  UART0->UARTIBRD  =26;              // ibrd : 48MHz/115200/16 = 26
  UART0->UARTFBRD  =0;               // fbrd : 48MHz/115200 - 16*ibrd = 0
#else
  UART0->UARTIBRD  =67;              // ibrd : 125MHz/115200/16 = 67
  UART0->UARTFBRD  =13;              // fbrd : 125MHz/115200 - 16*ibrd = 13
#endif
  UART0->UARTLCR_H =0x60;            // Line control : 8N1
  UART0->UARTCR    =0x301;           // cr : Enable TX and RX, UART enable
  UART0->UARTRSR   =0xA;             // Clear buffer overrun if any

  return;
}

unsigned char uart_putc (unsigned char ch)
{
  while (UART0->UARTFR & 0x20);      // Wait if Transmit Holding register is full
  UART0->UARTDR = ch;                // write to transmit holding register

  return ch;
}

int stdout_putchar (int ch)
{
  uart_putc((unsigned char)ch);

	return ch;
}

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
  SysTick IRQ Handler
 *----------------------------------------------------------------------------*/
void SysTick_Handler (void);
void SysTick_Handler (void)
{
  static uint32_t ticks;

  switch (ticks++) {
    case  10:
      led_On(7u);
      break;
    case 30:
      led_Off(7u);
      break;
    case 99:
			printf ("Hello World \n");
				
      ticks = 0;
      break;
    default:
      if (ticks > 99) {
        ticks = 0;
      }
  }
}


/*----------------------------------------------------------------------------
  Main function
 *----------------------------------------------------------------------------*/
int main (void)
{
	uart_init();
	led_init ();

  SysTick_Config(SystemCoreClock / 100);  /* Generate interrupt each 10 ms */

  while (1) {
		__NOP();
  }
}
