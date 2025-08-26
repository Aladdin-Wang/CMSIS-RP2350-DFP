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
 * Flash Programming Helper Functions for RP2350 Pico2
 */

                .syntax  unified

                .thumb
                .section .text
                .align   2

                .thumb_func
                .type    seedRCPs, %function
                .global  seedRCPs
                .fnstart
                .cantunwind
seedRCPs:
                 // only initialize canary seeds if they haven't been (as to do so twice is a fault)
                 mrc p7, #1, apsr_nzcv, c0, c0, #0
                 bmi 1f
                 // todo amy - i dont think it much matters what we initialized to, since we must be running under some form
                 //            of non secure boot already
                 mcrr p7, #8, r0, r0, c0
                 mcrr p7, #8, r0, r0, c1
                 sev
1:
                 bx   lr

                .fnend
                .size    seedRCPs, . - seedRCPs

                .end
