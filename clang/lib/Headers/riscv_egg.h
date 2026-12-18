/*===---- riscv_egg.h - Eggtronic XEggMac and XEggArith intrinsics ---------===
 *
 * Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
 * See https://llvm.org/LICENSE.txt for license information.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 *===-----------------------------------------------------------------------===
 *
 * C intrinsics for the Eggtronic XEggMac and XEggArith extensions of the
 * Peregrine core. Include this header when compiling with
 * -march=..._xeggmac and/or -march=..._xeggarith.
 *
 * Most code does not need it. The compiler selects every instruction of the
 * two extensions by itself from plain int64_t and uint64_t arithmetic:
 *
 *   wmul, wmulu, wmulsu      (int64_t)a * b      a, b 32-bit, in the three
 *                                                 combinations of signs
 *   wmacc, wmaccu, wmaccsu   acc + (int64_t)a * b
 *   addd, subd               a + b, a - b, -a    on 64-bit values
 *   waddu, wsubu             (uint64_t)ua + ub, (uint64_t)ua - ub
 *   waddau, wsubau           acc + ua, acc - ua  ua a uint32_t
 *   wsll, wsla               (uint64_t)ua << n, (int64_t)a << n
 *   wslli, wslai             the same by a constant below 32
 *   nsrli, nsrai             x >> k, x << k      x 64-bit, k a constant
 *   nsrl, nsra               x >> n              x 64-bit, n a variable
 *   slx, srx                 x << n, and x >> n with n known below 32
 *   mvm, mvmn, merge         (a & m) | (b & ~m)  on 32-bit values
 *   cv.mac, cv.msu           acc + a * b, acc - a * b   on 32-bit values
 *
 * Each intrinsic below emits exactly its one instruction, whatever the
 * optimizer would have made of the equivalent C: operands that are constants
 * are not folded away and the operation is not merged with its neighbours.
 * That is what a directed test of the instruction needs, and what a kernel
 * needs when the instruction has to be there. For this reason they are
 * written as inline assembly and not as builtins that lower to plain
 * arithmetic. A 64-bit operand or result lives in a register pair, an even
 * register with the low word and the odd one after it with the high word.
 *
 * cv.mac and cv.msu have builtins of their own: <riscv_corev_mac.h>, which
 * this header includes.
 *
 *===-----------------------------------------------------------------------===
 */

#ifndef __RISCV_EGG_H
#define __RISCV_EGG_H

#include <stdint.h>

#include <riscv_corev_mac.h>

#if defined(__cplusplus)
extern "C" {
#endif

#if __riscv_xlen == 32

#define __DEFAULT_FN_ATTRS __attribute__((__always_inline__, __nodebug__))

#if defined(__riscv_xeggmac)

#define __riscv_intrinsic_xeggmac 1

/* wmul rd, rs1, rs2: rd = rs1 * rs2, both signed. */
static __inline__ int64_t __DEFAULT_FN_ATTRS __riscv_egg_wmul(int32_t __a,
                                                              int32_t __b) {
  int64_t __r;
  __asm__("wmul %0, %1, %2" : "=R"(__r) : "r"(__a), "r"(__b));
  return __r;
}

/* wmulu rd, rs1, rs2: rd = rs1 * rs2, both unsigned. */
static __inline__ uint64_t __DEFAULT_FN_ATTRS __riscv_egg_wmulu(uint32_t __a,
                                                                uint32_t __b) {
  uint64_t __r;
  __asm__("wmulu %0, %1, %2" : "=R"(__r) : "r"(__a), "r"(__b));
  return __r;
}

/* wmulsu rd, rs1, rs2: rd = rs1 * rs2, rs1 signed and rs2 unsigned. */
static __inline__ int64_t __DEFAULT_FN_ATTRS __riscv_egg_wmulsu(int32_t __a,
                                                                uint32_t __b) {
  int64_t __r;
  __asm__("wmulsu %0, %1, %2" : "=R"(__r) : "r"(__a), "r"(__b));
  return __r;
}

/* wmacc rd, rs1, rs2: rd = rd + rs1 * rs2, both signed. */
static __inline__ int64_t __DEFAULT_FN_ATTRS __riscv_egg_wmacc(int64_t __acc,
                                                               int32_t __a,
                                                               int32_t __b) {
  __asm__("wmacc %0, %1, %2" : "+R"(__acc) : "r"(__a), "r"(__b));
  return __acc;
}

/* wmaccu rd, rs1, rs2: rd = rd + rs1 * rs2, both unsigned. */
static __inline__ uint64_t __DEFAULT_FN_ATTRS __riscv_egg_wmaccu(uint64_t __acc,
                                                                 uint32_t __a,
                                                                 uint32_t __b) {
  __asm__("wmaccu %0, %1, %2" : "+R"(__acc) : "r"(__a), "r"(__b));
  return __acc;
}

/* wmaccsu rd, rs1, rs2: rd = rd + rs1 * rs2, rs1 signed and rs2 unsigned. */
static __inline__ int64_t __DEFAULT_FN_ATTRS __riscv_egg_wmaccsu(int64_t __acc,
                                                                 int32_t __a,
                                                                 uint32_t __b) {
  __asm__("wmaccsu %0, %1, %2" : "+R"(__acc) : "r"(__a), "r"(__b));
  return __acc;
}

#endif /* defined(__riscv_xeggmac) */

#if defined(__riscv_xeggarith)

#define __riscv_intrinsic_xeggarith 1

/* addd rd, rs1, rs2: rd = rs1 + rs2 on 64-bit values. */
static __inline__ uint64_t __DEFAULT_FN_ATTRS __riscv_egg_addd(uint64_t __a,
                                                               uint64_t __b) {
  uint64_t __r;
  __asm__("addd %0, %1, %2" : "=R"(__r) : "R"(__a), "R"(__b));
  return __r;
}

/* subd rd, rs1, rs2: rd = rs1 - rs2 on 64-bit values. */
static __inline__ uint64_t __DEFAULT_FN_ATTRS __riscv_egg_subd(uint64_t __a,
                                                               uint64_t __b) {
  uint64_t __r;
  __asm__("subd %0, %1, %2" : "=R"(__r) : "R"(__a), "R"(__b));
  return __r;
}

/* waddau rd, rs1, rs2: rd = rd + rs1 + rs2, rs1 and rs2 zero extended. */
static __inline__ uint64_t __DEFAULT_FN_ATTRS __riscv_egg_waddau(uint64_t __acc,
                                                                 uint32_t __a,
                                                                 uint32_t __b) {
  __asm__("waddau %0, %1, %2" : "+R"(__acc) : "r"(__a), "r"(__b));
  return __acc;
}

/* wsubau rd, rs1, rs2: rd = rd + rs1 - rs2, rs1 and rs2 zero extended. */
static __inline__ uint64_t __DEFAULT_FN_ATTRS __riscv_egg_wsubau(uint64_t __acc,
                                                                 uint32_t __a,
                                                                 uint32_t __b) {
  __asm__("wsubau %0, %1, %2" : "+R"(__acc) : "r"(__a), "r"(__b));
  return __acc;
}

/* waddu rd, rs1, rs2: rd = rs1 + rs2, both zero extended. */
static __inline__ uint64_t __DEFAULT_FN_ATTRS __riscv_egg_waddu(uint32_t __a,
                                                                uint32_t __b) {
  uint64_t __r;
  __asm__("waddu %0, %1, %2" : "=R"(__r) : "r"(__a), "r"(__b));
  return __r;
}

/* wsubu rd, rs1, rs2: rd = rs1 - rs2, both zero extended. */
static __inline__ uint64_t __DEFAULT_FN_ATTRS __riscv_egg_wsubu(uint32_t __a,
                                                                uint32_t __b) {
  uint64_t __r;
  __asm__("wsubu %0, %1, %2" : "=R"(__r) : "r"(__a), "r"(__b));
  return __r;
}

/* wsll rd, rs1, rs2: rd = rs1, zero extended to 64 bits, shifted left by the
 * low six bits of rs2. */
static __inline__ uint64_t __DEFAULT_FN_ATTRS __riscv_egg_wsll(uint32_t __a,
                                                               uint32_t __n) {
  uint64_t __r;
  __asm__("wsll %0, %1, %2" : "=R"(__r) : "r"(__a), "r"(__n));
  return __r;
}

/* wsla rd, rs1, rs2: as wsll, with rs1 sign extended. */
static __inline__ int64_t __DEFAULT_FN_ATTRS __riscv_egg_wsla(int32_t __a,
                                                              uint32_t __n) {
  int64_t __r;
  __asm__("wsla %0, %1, %2" : "=R"(__r) : "r"(__a), "r"(__n));
  return __r;
}

/* nsrl rd, rs1, rs2: rd = the low 32 bits of rs1 shifted right logically by
 * the low six bits of rs2, rs1 a 64-bit value. */
static __inline__ uint32_t __DEFAULT_FN_ATTRS __riscv_egg_nsrl(uint64_t __x,
                                                               uint32_t __n) {
  uint32_t __r;
  __asm__("nsrl %0, %1, %2" : "=r"(__r) : "R"(__x), "r"(__n));
  return __r;
}

/* nsra rd, rs1, rs2: as nsrl, with an arithmetic shift. */
static __inline__ int32_t __DEFAULT_FN_ATTRS __riscv_egg_nsra(int64_t __x,
                                                              uint32_t __n) {
  int32_t __r;
  __asm__("nsra %0, %1, %2" : "=r"(__r) : "R"(__x), "r"(__n));
  return __r;
}

/* slx rd, rs1, rs2: rd above rs1 as one 64-bit word, shifted left by the low
 * five bits of rs2. rd = the high 32 bits of the result. */
static __inline__ uint32_t __DEFAULT_FN_ATTRS __riscv_egg_slx(uint32_t __hi,
                                                              uint32_t __lo,
                                                              uint32_t __n) {
  __asm__("slx %0, %1, %2" : "+r"(__hi) : "r"(__lo), "r"(__n));
  return __hi;
}

/* srx rd, rs1, rs2: rs1 above rd as one 64-bit word, shifted right by the low
 * five bits of rs2. rd = the low 32 bits of the result. */
static __inline__ uint32_t __DEFAULT_FN_ATTRS __riscv_egg_srx(uint32_t __lo,
                                                              uint32_t __hi,
                                                              uint32_t __n) {
  __asm__("srx %0, %1, %2" : "+r"(__lo) : "r"(__hi), "r"(__n));
  return __lo;
}

/* mvm rd, rs1, rs2: rd = rs1 where rs2 has a bit set, rd elsewhere. */
static __inline__ uint32_t __DEFAULT_FN_ATTRS __riscv_egg_mvm(uint32_t __d,
                                                              uint32_t __a,
                                                              uint32_t __mask) {
  __asm__("mvm %0, %1, %2" : "+r"(__d) : "r"(__a), "r"(__mask));
  return __d;
}

/* mvmn rd, rs1, rs2: rd = rd where rs2 has a bit set, rs1 elsewhere. */
static __inline__ uint32_t __DEFAULT_FN_ATTRS
__riscv_egg_mvmn(uint32_t __d, uint32_t __a, uint32_t __mask) {
  __asm__("mvmn %0, %1, %2" : "+r"(__d) : "r"(__a), "r"(__mask));
  return __d;
}

/* merge rd, rs1, rs2: rd = rs2 where rd has a bit set, rs1 elsewhere. The
 * mask is the destination. */
static __inline__ uint32_t __DEFAULT_FN_ATTRS __riscv_egg_merge(uint32_t __mask,
                                                                uint32_t __a,
                                                                uint32_t __b) {
  __asm__("merge %0, %1, %2" : "+r"(__mask) : "r"(__a), "r"(__b));
  return __mask;
}

/* nsrli rd, rs1, shamt: rd = the low 32 bits of rs1 shifted right logically
 * by shamt, rs1 a 64-bit value. shamt is part of the instruction: it must be
 * a constant from 0 to 63, which is why this is a macro. */
#define __riscv_egg_nsrli(__x, __shamt)                                        \
  __extension__({                                                              \
    uint64_t __egg_x = (__x);                                                  \
    uint32_t __egg_r;                                                          \
    __asm__("nsrli %0, %1, %2" : "=r"(__egg_r) : "R"(__egg_x), "i"(__shamt));  \
    __egg_r;                                                                   \
  })

/* nsrai rd, rs1, shamt: as nsrli, with an arithmetic shift. */
#define __riscv_egg_nsrai(__x, __shamt)                                        \
  __extension__({                                                              \
    int64_t __egg_x = (__x);                                                   \
    int32_t __egg_r;                                                           \
    __asm__("nsrai %0, %1, %2" : "=r"(__egg_r) : "R"(__egg_x), "i"(__shamt));  \
    __egg_r;                                                                   \
  })

/* wslli rd, rs1, shamt: rd = rs1, zero extended to 64 bits, shifted left by
 * shamt, a constant from 0 to 63 as for nsrli. */
#define __riscv_egg_wslli(__a, __shamt)                                        \
  __extension__({                                                              \
    uint32_t __egg_a = (__a);                                                  \
    uint64_t __egg_r;                                                          \
    __asm__("wslli %0, %1, %2" : "=R"(__egg_r) : "r"(__egg_a), "i"(__shamt));  \
    __egg_r;                                                                   \
  })

/* wslai rd, rs1, shamt: as wslli, with rs1 sign extended. */
#define __riscv_egg_wslai(__a, __shamt)                                        \
  __extension__({                                                              \
    int32_t __egg_a = (__a);                                                   \
    int64_t __egg_r;                                                           \
    __asm__("wslai %0, %1, %2" : "=R"(__egg_r) : "r"(__egg_a), "i"(__shamt));  \
    __egg_r;                                                                   \
  })

#endif /* defined(__riscv_xeggarith) */

#undef __DEFAULT_FN_ATTRS

#endif /* __riscv_xlen == 32 */

#if defined(__cplusplus)
}
#endif

#endif /* __RISCV_EGG_H */
