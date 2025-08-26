/*---------------------------------------------------------------------------
 * Name:    rp2350_bootmetadata.c
 * Purpose: RP2350 Boot Metadata
 *---------------------------------------------------------------------------*/
/*
 * Copyright (c) 2024 Arm Limited or its affiliates. All rights reserved.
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

#include "rp2350.h"
#include <stdint.h>

extern const VECTOR_TABLE_Type __VECTOR_TABLE[];

extern const uint32_t bootmetadata[];
       const uint32_t bootmetadata[] __attribute__((used, section(".bootmetadata"))) = {
#ifndef XSPI_2
  0xffffded3,    // PICOBIN_BLOCK_MARKER_START

  // IMAGE_DEF item
  0x10210142,    // .byte  PICOBIN_BLOCK_ITEM_1BS_IMAGE_TYPE
                 // .byte  1 (1 word in size)
                 // .hword PICOBIN_IMAGE_TYPE_IMAGE_TYPE_AS_BITS(EXE) |
                 //        PICOBIN_IMAGE_TYPE_EXE_SECURITY_AS_BITS(S) |
                 //        PICOBIN_IMAGE_TYPE_EXE_CPU_AS_BITS(ARM) |
                 //        PICOBIN_IMAGE_TYPE_EXE_CHIP_AS_BITS(RP2350)

  // VECTOR_TABLE item
  0x00000203,                   // .byte  PICOBIN_BLOCK_ITEM_1BS_VECTOR_TABLE
                                // .byte  2 (2 words in size)
                                // .byte  0 (padding)
                                // .byte  0 (padding)
  (uintptr_t)__VECTOR_TABLE,    // .word  vector_table (runtime address)

  0x000003ff,    // .byte  PICOBIN_BLOCK_ITEM_2BS_LAST
                 // .hword 3 (3 word of total contents)
                 // .byte  0 (padding)

  0x00000000,    // relative link to next in block loop -- 0 for 1-block loop

  0xab123579     // PICOBIN_BLOCK_MARKER_END
#else
  0xffffded3,    // PICOBIN_BLOCK_MARKER_START

  // IMAGE_DEF item
  0x10210142,    // .byte  PICOBIN_BLOCK_ITEM_1BS_IMAGE_TYPE
                 // .byte  1 (1 word in size)
                 // .hword PICOBIN_IMAGE_TYPE_IMAGE_TYPE_AS_BITS(EXE) |
                 //        PICOBIN_IMAGE_TYPE_EXE_SECURITY_AS_BITS(S) |
                 //        PICOBIN_IMAGE_TYPE_EXE_CPU_AS_BITS(ARM) |
                 //        PICOBIN_IMAGE_TYPE_EXE_CHIP_AS_BITS(RP2350)

  0x000001ff,    // .byte PICOBIN_BLOCK_ITEM_2BS_LAST
                 // .hword 1 (1 word of total contents)
                 // .byte 0 (padding)

  0x00000000,    // relative link to next in block loop -- 0 for 1-block loop

  0xab123579     // PICOBIN_BLOCK_MARKER_END
#endif
};

