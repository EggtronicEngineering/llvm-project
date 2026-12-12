/*===---- riscv_corev_mac.h - CORE-V multiply-accumulate intrinsics --------===
 *
 * Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
 * See https://llvm.org/LICENSE.txt for license information.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 *===-----------------------------------------------------------------------===
 *
 * C intrinsics for the 32-bit multiply-accumulate and multiply-subtract of
 * the CORE-V XCVmac extension, cv.mac and cv.msu. The Eggtronic XEggMac
 * extension has the same two instructions, so the header works with either
 * -march=..._xcvmac or -march=..._xeggmac.
 *
 * The compiler also selects both instructions by itself from plain C
 * (acc + a * b, acc - a * b). The intrinsics are for the places where the
 * instruction has to be there whatever the optimizer does.
 *
 *===-----------------------------------------------------------------------===
 */

#ifndef __RISCV_COREV_MAC_H
#define __RISCV_COREV_MAC_H

#include <stdint.h>

#if defined(__cplusplus)
extern "C" {
#endif

#define __riscv_intrinsic_xcvmac 1

#if defined(__riscv_xcvmac) || defined(__riscv_xeggmac)

#define __DEFAULT_FN_ATTRS __attribute__((__always_inline__, __nodebug__))

/* cv.mac rd, rs1, rs2: rd = rd + rs1 * rs2, the low 32 bits. */
static __inline__ int32_t __DEFAULT_FN_ATTRS
__riscv_cv_mac_mac(int32_t a, int32_t b, int32_t accumulator) {
  return __builtin_riscv_cv_mac_mac(a, b, accumulator);
}

/* cv.msu rd, rs1, rs2: rd = rd - rs1 * rs2, the low 32 bits. */
static __inline__ int32_t __DEFAULT_FN_ATTRS
__riscv_cv_mac_msu(int32_t a, int32_t b, int32_t accumulator) {
  return __builtin_riscv_cv_mac_msu(a, b, accumulator);
}

#undef __DEFAULT_FN_ATTRS

#endif // defined(__riscv_xcvmac) || defined(__riscv_xeggmac)

#if defined(__cplusplus)
}
#endif

#endif // define __RISCV_COREV_MAC_H
