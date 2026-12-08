/* Copyright 2024 bvbhu
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#pragma once

#include_next <board.h>

/* F411 走的是通用板 GENERIC_STM32_F411XE，其 board.h 来自 Nucleo-F411RE，
 * 默认 HSE = 8 MHz。本板实测晶振丝印 8.000 MHz，与默认值一致。
 *
 * ⚠️ 关键：STM32_HSECLK 必须和硬件晶振一致。mcuconf.h 里
 *     STM32_PLLM_VALUE = STM32_HSECLK / 1000000，这里填错会让 PLL 的 VCO
 *     输入错，USB 时钟不再是 48 MHz → USB 枚举失败。表现为灯亮（RGB 在跑）
 *     但 Vial / 系统完全检测不到设备。本板曾误填 16 MHz（实际 8 MHz），
 *     USB 掉到 24 MHz，就是这个现象。
 *
 * 以后换板若晶振不同，改本行并重新编译：
 *   8  MHz（本板，默认）  8000000
 *   16 MHz               16000000
 *   25 MHz               25000000
 * mcuconf.h 的 PLLM/N/P/Q 公式会自动随 STM32_HSECLK 重算到 SYSCLK 96 MHz / USB 48 MHz。
 */
#undef STM32_HSECLK
#define STM32_HSECLK 8000000
// #define STM32_HSECLK 16000000
// #define STM32_HSECLK 25000000
