// RUN: not %clang_cc1 -triple riscv32 -emit-llvm %s -o /dev/null 2>&1 \
// RUN:     | FileCheck %s --check-prefix=MAC
// RUN: not %clang_cc1 -triple riscv32 -DMSU -emit-llvm %s -o /dev/null 2>&1 \
// RUN:     | FileCheck %s --check-prefix=MSU
// RUN: not %clang_cc1 -triple riscv32 -target-feature +xeggarith -emit-llvm \
// RUN:     %s -o /dev/null 2>&1 | FileCheck %s --check-prefix=MAC

// The builtins of cv.mac and cv.msu need XCVmac or XEggMac. XEggArith alone
// does not have them.

#ifndef MSU
// MAC: error: '__builtin_riscv_cv_mac_mac' needs target feature xcvmac|xeggmac
int test_mac_mac(int a, int b, int acc) {
  return __builtin_riscv_cv_mac_mac(a, b, acc);
}
#else
// MSU: error: '__builtin_riscv_cv_mac_msu' needs target feature xcvmac|xeggmac
int test_mac_msu(int a, int b, int acc) {
  return __builtin_riscv_cv_mac_msu(a, b, acc);
}
#endif
