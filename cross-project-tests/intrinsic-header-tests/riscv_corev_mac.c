// REQUIRES: riscv-registered-target
// expected-no-diagnostics

// RUN: %clang %s -O2 -S -o - --target=riscv32 -march=rv32i_xcvmac \
// RUN:   -Werror -Wextra -Xclang -verify \
// RUN:   | FileCheck %s
// RUN: %clang %s -O2 -S -o - --target=riscv32 -march=rv32i_xeggmac \
// RUN:   -Werror -Wextra -Xclang -verify \
// RUN:   | FileCheck %s

// <riscv_corev_mac.h> gives cv.mac and cv.msu, with XCVmac and with the
// Eggtronic XEggMac extension.

#include <riscv_corev_mac.h>

// CHECK-LABEL: test_mac_mac:
// CHECK: cv.mac
int32_t test_mac_mac(int32_t a0, int32_t a1, int32_t a2) {
  return __riscv_cv_mac_mac(a0, a1, a2);
}

// CHECK-LABEL: test_mac_msu:
// CHECK: cv.msu
int32_t test_mac_msu(int32_t a0, int32_t a1, int32_t a2) {
  return __riscv_cv_mac_msu(a0, a1, a2);
}

// The builtins are not folded when the operands are constants: the
// instruction is there.
// CHECK-LABEL: test_mac_mac_const:
// CHECK: cv.mac
int32_t test_mac_mac_const(void) {
  return __riscv_cv_mac_mac(3, 5, 7);
}
