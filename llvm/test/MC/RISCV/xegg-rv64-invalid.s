# RUN: not llvm-mc -triple=riscv64 -mattr=+xeggmac,+xeggarith %s 2>&1 \
# RUN:     | FileCheck %s

## The instructions of XEggMac and XEggArith exist on RV32 only. cv.mac and
## cv.msu say so. The others work on RV32 register pairs, which RV64 does not
## have, so the assembler finds no instruction with these operands.

cv.mac a0, a1, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: RV32I Base Instruction Set{{$}}
cv.msu a0, a1, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: RV32I Base Instruction Set{{$}}

wmul a2, a0, a1 # CHECK: :[[@LINE]]:1: error: invalid instruction
wmulu a2, a0, a1 # CHECK: :[[@LINE]]:1: error: invalid instruction
wmulsu a2, a0, a1 # CHECK: :[[@LINE]]:1: error: invalid instruction
wmacc a2, a0, a1 # CHECK: :[[@LINE]]:1: error: invalid instruction
wmaccu a2, a0, a1 # CHECK: :[[@LINE]]:1: error: invalid instruction
wmaccsu a2, a0, a1 # CHECK: :[[@LINE]]:1: error: invalid instruction

addd a4, a0, a2 # CHECK: :[[@LINE]]:6: error: invalid operand for instruction
subd a4, a0, a2 # CHECK: :[[@LINE]]:6: error: invalid operand for instruction
waddau a2, a0, a1 # CHECK: :[[@LINE]]:1: error: invalid instruction
wsubau a2, a0, a1 # CHECK: :[[@LINE]]:1: error: invalid instruction
nsrli a4, a0, 17 # CHECK: :[[@LINE]]:1: error: invalid instruction
nsrai a4, a0, 17 # CHECK: :[[@LINE]]:1: error: invalid instruction
nsra a4, a0, a2 # CHECK: :[[@LINE]]:1: error: invalid instruction
