// RUN: %clang_cc1 -triple riscv32 -target-feature +m -target-feature +xeggmac \
// RUN:     -E -dM %s | FileCheck %s --check-prefix=MAC
// RUN: %clang_cc1 -triple riscv32 -target-feature +xeggarith \
// RUN:     -E -dM %s | FileCheck %s --check-prefix=ARITH
// RUN: %clang_cc1 -triple riscv32 -E -dM %s | FileCheck %s --check-prefix=NONE
// RUN: %clang_cc1 -triple riscv64 -target-feature +m -target-feature +xeggmac \
// RUN:     -target-feature +xeggarith -E -dM %s \
// RUN:     | FileCheck %s --check-prefix=NONE

// <riscv_egg.h> declares the intrinsics of an extension only when that
// extension is enabled, and only on RV32. It says which ones it declared
// through the __riscv_intrinsic_* macros.

#include <riscv_egg.h>

// MAC-NOT: __riscv_intrinsic_xeggarith
// MAC: #define __riscv_intrinsic_xeggmac 1
// MAC-NOT: __riscv_intrinsic_xeggarith

// ARITH-NOT: __riscv_intrinsic_xeggmac
// ARITH: #define __riscv_intrinsic_xeggarith 1
// ARITH-NOT: __riscv_intrinsic_xeggmac

// NONE-NOT: __riscv_intrinsic_xegg
