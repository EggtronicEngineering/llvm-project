# RUN: not llvm-mc -triple=riscv32 -mattr=+xeggmac %s 2>&1 | FileCheck %s

## XEggMac enables eight instructions only. The rest of XCVmac and of P stays
## unavailable, and so does XEggArith.

## The other XCVmac instructions.
cv.mulsn t0, t1, t2, 0 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'XCVmac' (CORE-V Multiply-Accumulate){{$}}
cv.mulhhsn t0, t1, t2, 0 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'XCVmac' (CORE-V Multiply-Accumulate){{$}}
cv.macsn t0, t1, t2, 0 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'XCVmac' (CORE-V Multiply-Accumulate){{$}}
cv.machhun t0, t1, t2, 0 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'XCVmac' (CORE-V Multiply-Accumulate){{$}}
cv.muls t0, t1, t2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'XCVmac' (CORE-V Multiply-Accumulate){{$}}

## The other widening instructions of P.
wadd a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
wadda a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
wsub a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
wsuba a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
mqwacc a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
pwmul.h a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
pwmacc.h a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
macc.h00 a0, a1, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
mulh.h1 a0, a1, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}

## The instructions of XEggArith.
addd a4, a0, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic){{$}}
waddau a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic){{$}}
nsra a4, a0, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic){{$}}
waddu a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic){{$}}
wsll a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic){{$}}
slx a0, a1, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic) on RV32{{$}}
merge a0, a1, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic) on RV32{{$}}

## The destination pair is named by its even register.
wmul a3, a0, a1 # CHECK: :[[@LINE]]:6: error: register must be even
wmacc a1, a0, a1 # CHECK: :[[@LINE]]:7: error: register must be even
