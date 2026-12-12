// RUN: %clang --target=riscv32-unknown-elf -march=rv32i -E -dM %s \
// RUN:   -o - | FileCheck %s
// RUN: %clang --target=riscv32-unknown-elf -march=rv32i_xcvmac -E -dM %s \
// RUN:   -o - | FileCheck %s

// CHECK-NOT: __riscv_xeggarith {{.*$}}
// CHECK-NOT: __riscv_xeggmac {{.*$}}

// RUN: %clang --target=riscv32-unknown-elf \
// RUN:   -march=rv32i_xeggmac -E -dM %s \
// RUN:   -o - | FileCheck --check-prefix=CHECK-XEGGMAC-EXT %s
// CHECK-XEGGMAC-EXT: __riscv_xeggmac 1000000{{$}}
// CHECK-XEGGMAC-EXT: __riscv_zmmul 1000000{{$}}

// RUN: %clang --target=riscv32-unknown-elf \
// RUN:   -march=rv32i_xeggarith -E -dM %s \
// RUN:   -o - | FileCheck --check-prefix=CHECK-XEGGARITH-EXT %s
// CHECK-XEGGARITH-EXT: __riscv_xeggarith 1000000{{$}}

// The instruction set of the Eggtronic Peregrine core.
// RUN: %clang --target=riscv32-unknown-elf -mabi=ilp32 \
// RUN:   -march=rv32imc_zicntr_zicsr_zifencei_zfinx_zcb_zcmp_zba_zbb_zbc_zbkb_zbkc_zbkx_zbs_xeggarith_xeggmac \
// RUN:   -E -dM %s -o - | FileCheck --check-prefix=CHECK-PEREGRINE %s
// CHECK-PEREGRINE-DAG: __riscv_xeggarith 1000000{{$}}
// CHECK-PEREGRINE-DAG: __riscv_xeggmac 1000000{{$}}
// CHECK-PEREGRINE-DAG: __riscv_zfinx 1000000{{$}}
// CHECK-PEREGRINE-DAG: __riscv_zcmp 1000000{{$}}
// CHECK-PEREGRINE-DAG: __riscv_zbkx 1000000{{$}}
