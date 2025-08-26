#include "rp2350.h"

void stdio_init(void);
int stdout_putchar (int ch) ;
void uart_init(void);
unsigned char uart_putc(unsigned char my_ch);
unsigned char uart_getc(void);

void stdio_init(void)
{
	uart_init();
	return;
}

int stdout_putchar (int ch) 
{
  if (ch==10) uart_putc((unsigned char)13);
	return ((int) uart_putc((unsigned char)ch));
}

void uart_init (void)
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

unsigned char uart_getc (void)
{
  while ((UART0->UARTFR & 0x10));    // Wait if Receive Holding register is empty
  return (UART0->UARTDR);
}
