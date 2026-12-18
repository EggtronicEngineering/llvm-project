// REQUIRES: riscv-registered-target
// expected-no-diagnostics

// RUN: %clang %s -O2 -S -o - --target=riscv32 \
// RUN:   -march=rv32im_xeggarith_xeggmac \
// RUN:   -Werror -Wextra -Xclang -verify \
// RUN:   | FileCheck %s
// RUN: %clang %s -Os -S -o - --target=riscv32 -mabi=ilp32 \
// RUN:   -march=rv32imc_zicntr_zicsr_zifencei_zfinx_zcb_zcmp_zba_zbb_zbc_zbkb_zbkc_zbkx_zbs_xeggarith_xeggmac \
// RUN:   -Werror -Wextra -Xclang -verify \
// RUN:   | FileCheck %s

// <riscv_egg.h>: each intrinsic is exactly its one instruction, with the
// 64-bit values in the register pairs the calling convention puts them in.

#include <riscv_egg.h>

// CHECK-LABEL: test_wmul:
// CHECK:       wmul a0, a0, a1
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
int64_t test_wmul(int32_t a, int32_t b) { return __riscv_egg_wmul(a, b); }

// CHECK-LABEL: test_wmulu:
// CHECK:       wmulu a0, a0, a1
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint64_t test_wmulu(uint32_t a, uint32_t b) { return __riscv_egg_wmulu(a, b); }

// CHECK-LABEL: test_wmulsu:
// CHECK:       wmulsu a0, a0, a1
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
int64_t test_wmulsu(int32_t a, uint32_t b) { return __riscv_egg_wmulsu(a, b); }

// CHECK-LABEL: test_wmacc:
// CHECK:       wmacc a0, a2, a3
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
int64_t test_wmacc(int64_t acc, int32_t a, int32_t b) {
  return __riscv_egg_wmacc(acc, a, b);
}

// CHECK-LABEL: test_wmaccu:
// CHECK:       wmaccu a0, a2, a3
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint64_t test_wmaccu(uint64_t acc, uint32_t a, uint32_t b) {
  return __riscv_egg_wmaccu(acc, a, b);
}

// CHECK-LABEL: test_wmaccsu:
// CHECK:       wmaccsu a0, a2, a3
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
int64_t test_wmaccsu(int64_t acc, int32_t a, uint32_t b) {
  return __riscv_egg_wmaccsu(acc, a, b);
}

// CHECK-LABEL: test_addd:
// CHECK:       addd a0, a0, a2
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint64_t test_addd(uint64_t a, uint64_t b) { return __riscv_egg_addd(a, b); }

// CHECK-LABEL: test_subd:
// CHECK:       subd a0, a0, a2
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint64_t test_subd(uint64_t a, uint64_t b) { return __riscv_egg_subd(a, b); }

// CHECK-LABEL: test_waddau:
// CHECK:       waddau a0, a2, a3
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint64_t test_waddau(uint64_t acc, uint32_t a, uint32_t b) {
  return __riscv_egg_waddau(acc, a, b);
}

// CHECK-LABEL: test_wsubau:
// CHECK:       wsubau a0, a2, a3
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint64_t test_wsubau(uint64_t acc, uint32_t a, uint32_t b) {
  return __riscv_egg_wsubau(acc, a, b);
}

// CHECK-LABEL: test_nsrli:
// CHECK:       nsrli a0, a0, 17
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint32_t test_nsrli(uint64_t x) { return __riscv_egg_nsrli(x, 17); }

// CHECK-LABEL: test_nsrai:
// CHECK:       nsrai a0, a0, 63
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
int32_t test_nsrai(int64_t x) { return __riscv_egg_nsrai(x, 63); }

// CHECK-LABEL: test_nsra:
// CHECK:       nsra a0, a0, a2
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
int32_t test_nsra(int64_t x, uint32_t n) { return __riscv_egg_nsra(x, n); }

// CHECK-LABEL: test_waddu:
// CHECK:       waddu a0, a0, a1
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint64_t test_waddu(uint32_t a, uint32_t b) { return __riscv_egg_waddu(a, b); }

// CHECK-LABEL: test_wsubu:
// CHECK:       wsubu a0, a0, a1
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint64_t test_wsubu(uint32_t a, uint32_t b) { return __riscv_egg_wsubu(a, b); }

// CHECK-LABEL: test_wsll:
// CHECK:       wsll a0, a0, a1
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint64_t test_wsll(uint32_t a, uint32_t n) { return __riscv_egg_wsll(a, n); }

// CHECK-LABEL: test_wsla:
// CHECK:       wsla a0, a0, a1
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
int64_t test_wsla(int32_t a, uint32_t n) { return __riscv_egg_wsla(a, n); }

// CHECK-LABEL: test_wslli:
// CHECK:       wslli a0, a0, 13
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint64_t test_wslli(uint32_t a) { return __riscv_egg_wslli(a, 13); }

// CHECK-LABEL: test_wslai:
// CHECK:       wslai a0, a0, 63
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
int64_t test_wslai(int32_t a) { return __riscv_egg_wslai(a, 63); }

// CHECK-LABEL: test_nsrl:
// CHECK:       nsrl a0, a0, a2
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint32_t test_nsrl(uint64_t x, uint32_t n) { return __riscv_egg_nsrl(x, n); }

// The destination of the next five is their first operand as well.
// CHECK-LABEL: test_slx:
// CHECK:       slx a0, a1, a2
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint32_t test_slx(uint32_t hi, uint32_t lo, uint32_t n) {
  return __riscv_egg_slx(hi, lo, n);
}

// CHECK-LABEL: test_srx:
// CHECK:       srx a0, a1, a2
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint32_t test_srx(uint32_t lo, uint32_t hi, uint32_t n) {
  return __riscv_egg_srx(lo, hi, n);
}

// CHECK-LABEL: test_mvm:
// CHECK:       mvm a0, a1, a2
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint32_t test_mvm(uint32_t d, uint32_t a, uint32_t mask) {
  return __riscv_egg_mvm(d, a, mask);
}

// CHECK-LABEL: test_mvmn:
// CHECK:       mvmn a0, a1, a2
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint32_t test_mvmn(uint32_t d, uint32_t a, uint32_t mask) {
  return __riscv_egg_mvmn(d, a, mask);
}

// CHECK-LABEL: test_merge:
// CHECK:       merge a0, a1, a2
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
uint32_t test_merge(uint32_t mask, uint32_t a, uint32_t b) {
  return __riscv_egg_merge(mask, a, b);
}

// cv.mac and cv.msu come with the header too.
// CHECK-LABEL: test_mac:
// CHECK:       cv.mac
int32_t test_mac(int32_t a, int32_t b, int32_t acc) {
  return __riscv_cv_mac_mac(a, b, acc);
}

// Constant operands are not folded away: the instruction is executed, as a
// directed test of it needs.
// CHECK-LABEL: test_wmul_const:
// CHECK:       wmul a0, a0, a1
// CHECK-NEXT:  #NO_APP
// CHECK-NEXT:  ret
int64_t test_wmul_const(void) { return __riscv_egg_wmul(0x12345678, -5); }

// CHECK-LABEL: test_addd_const:
// CHECK:       addd
uint64_t test_addd_const(void) {
  return __riscv_egg_addd(0x00000000ffffffffull, 1);
}

// Used in a loop, the accumulator stays in one register pair.
// CHECK-LABEL: test_chain:
// CHECK:       wmacc [[ACC:[a-z0-9]+]], {{[a-z0-9]+}}, {{[a-z0-9]+}}
// CHECK:       nsrai a0, [[ACC]], 31
int32_t test_chain(const int32_t *a, const int32_t *b, int n) {
  int64_t acc = 0;
  for (int i = 0; i < n; i++)
    acc = __riscv_egg_wmacc(acc, a[i], b[i]);
  return __riscv_egg_nsrai(acc, 31);
}
