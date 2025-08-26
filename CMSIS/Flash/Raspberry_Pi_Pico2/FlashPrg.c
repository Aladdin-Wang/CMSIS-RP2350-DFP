/*
 * Copyright (c) 2024 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*
 * Flash Programming Functions for RP2350 Pico2
 */

#include "../FlashOS.h"

#include "hardware/flash.h"
#include "hardware/resets.h"

extern void seedRCPs (void);

#define SCB_CPACR_BASE   0xE000ED88U

unsigned long base_adr = 0x10000000;

/* function required from SDK */
void panic_unsupported(void) {
  while (1) {
    __NOP();
  }
}


/*
 *  Initialize Flash Programming Functions
 *    Parameter:      adr:  Device Base Address
 *                    clk:  Clock Frequency (Hz)
 *                    fnc:  Function Code (1 - Erase, 2 - Program, 3 - Verify)
 *    Return Value:   0 - OK,  1 - Failed
 */

#if defined FLASH_MEM
int Init (unsigned long adr, unsigned long clk, unsigned long fnc) {
	
  // Reset all peripherals to put system into a known state,
  // - except for QSPI pads and the XIP IO bank, as this is fatal if running from flash
  // - and the PLLs, as this is fatal if clock muxing has not been reset on this boot
  // - and USB, syscfg, as this disturbs USB-to-SWD on core 1
  reset_block(~(
          RESETS_RESET_IO_QSPI_BITS |
          RESETS_RESET_PADS_QSPI_BITS |
          RESETS_RESET_PLL_USB_BITS |
          RESETS_RESET_USBCTRL_BITS |
          RESETS_RESET_SYSCFG_BITS |
          RESETS_RESET_PLL_SYS_BITS |
          RESETS_RESET_TIMER0_BITS |
          RESETS_RESET_TIMER1_BITS
  ));


  *(uint32_t *)SCB_CPACR_BASE |= (3U << 7U*2U);   /* enable CP7 Full Access */

  seedRCPs();

  return (0);
}
#endif /* FLASH_MEM */



/*
 *  De-Initialize Flash Programming Functions
 *    Parameter:      fnc:  Function Code (1 - Erase, 2 - Program, 3 - Verify)
 *    Return Value:   0 - OK,  1 - Failed
 */

#if defined FLASH_MEM
int UnInit (unsigned long fnc) {

  return (0);
}
#endif /* FLASH_MEM */




/*
 *  Erase complete Flash Memory
 *    Return Value:   0 - OK,  1 - Failed
 */

#if defined FLASH_MEM
int EraseChip (void) {

  flash_range_erase(0,0x00200000);

  return (0);                                   // Done
}
#endif /* FLASH_MEM */



/*
 *  Erase Sector in Flash Memory
 *    Parameter:      adr:  Sector Address
 *    Return Value:   0 - OK,  1 - Failed
 */

#if defined FLASH_MEM
int EraseSector (unsigned long adr) {

  flash_range_erase(adr - base_adr, 4096);

  return (0);                                   // Done
}
#endif /* FLASH_MEM */


/*
 *  Program Page in Flash Memory
 *    Parameter:      adr:  Page Start Address
 *                    sz:   Page Size
 *                    buf:  Page Data
 *    Return Value:   0 - OK,  1 - Failed
 */

#ifdef FLASH_MEM
int ProgramPage (unsigned long adr, unsigned long sz, unsigned char *buf) {

  flash_range_program(adr - base_adr, buf, sz);

  return (0);                                   // Done
}
#endif /* FLASH_MEM */
