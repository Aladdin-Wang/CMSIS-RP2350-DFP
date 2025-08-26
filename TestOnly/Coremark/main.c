/*----------------------------------------------------------------------------
 * Name:    main.c
 * Purpose: Coremark main function
 *----------------------------------------------------------------------------*/

#include <stdio.h>

#include "RTE_Components.h"             // Component selection
#include  CMSIS_device_header           // Device header

extern int coremark_main (void);

/*----------------------------------------------------------------------------
  Main function
 *----------------------------------------------------------------------------*/
int main (void)
{
    //clock_init();
    coremark_main();

    while (1) {
        __NOP();
    }
}
