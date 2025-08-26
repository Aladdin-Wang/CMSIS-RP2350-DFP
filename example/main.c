
//#include "pico/stdlib.h"

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "cmsis_compiler.h"

#include "RTE_Components.h"
#include  CMSIS_device_header           // Device header
#include <assert.h>

#if defined(__PERF_COUNTER__) && __PERF_COUNTER__
#   include "perf_counter.h"
#else
#   define __cycleof__(...)
#endif

#undef __USE_EVENT_RECORDER__
#if defined(RTE_Compiler_EventRecorder) || defined(RTE_CMSIS_View_EventRecorder)
#   define __USE_EVENT_RECORDER__  1
#endif


#if __USE_EVENT_RECORDER__
#   include <EventRecorder.h>
#   include "EventRecorderConf.h"
#endif

#if EVENT_TIMESTAMP_SOURCE != 1
void SysTick_Handler(void)
{
}
#endif

#if !__USE_EVENT_RECORDER__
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
#endif


static void led_init (void)
{
  IO_BANK0->GPIO25_CTRL = 0x00000005; // sio0_25
  PADS_BANK0->GPIO25 = 0x20;          // Pull up enable, fast
  SIO->GPIO_OE_SET = 1u << 25;
}

static int32_t led_on (uint32_t num)
{
  (void)num;

  SIO->GPIO_OUT_SET = 1 << 25;

  return 0;
}

static int32_t led_off (uint32_t num)
{
  (void)num;

  SIO->GPIO_OUT_CLR = 1 << 25;

  return 0;
}

static void system_init(void)
{
    led_init();
    
    void SystemCoreClockUpdate (void);
    SystemCoreClockUpdate();

#if defined(__PERF_COUNTER__) && __PERF_COUNTER__
    init_cycle_counter(false);
#endif

#if __USE_EVENT_RECORDER__
    EventRecorderInitialize(0, 1);
#endif
    
}

#define TOP         (0x1FFF)

#ifndef ABS
#   define ABS(__N)    ((__N) < 0 ? -(__N) : (__N))
#endif
#ifndef _BV
#   define _BV(__N)    ((uint32_t)1<<(__N))
#endif


/*! \brief set the 16-level led gradation
 *! \param hwLevel gradation
 *! \return none
 */
static
void set_led_gradation(uint16_t hwLevel)
{
    static uint16_t s_hwCounter = 0;
    
    if (hwLevel >= s_hwCounter) {
        led_on(0);
    } else {
        led_off(0);
    }
    
    s_hwCounter++;
    s_hwCounter &= TOP;
}

void breath_led(void)
{
    static uint16_t s_hwCounter = 0;
    static int16_t s_nGray = (TOP >> 1);
    
    s_hwCounter++;
    if (!(s_hwCounter & (_BV(10)-1))) {
        s_nGray++; 
        if (s_nGray == TOP) {
            s_nGray = 0;
        }
    }
    
    set_led_gradation(ABS(s_nGray - (TOP >> 1)));
}

__WEAK
void _stage2_boot(void)
{}

int main(void)
{
    system_init();

    __cycleof__() {
        printf("Hello Pico-Template\r\n");
    }

#ifdef __PERF_COUNTER_COREMARK__
    coremark_main();
#endif

    while(1) {
        breath_led();
    }

}