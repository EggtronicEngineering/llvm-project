# RUN: not llvm-mc -triple=riscv32 -mattr=+xeggarith %s 2>&1 | FileCheck %s

## XEggArith enables nineteen instructions only. The rest of P stays
## unavailable, and so does XEggMac.

## The narrowing shifts of P that the extension does not have.
nsrar a4, a0, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
nsrari a4, a0, 17 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
nclipi a4, a0, 17 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
nclip a4, a0, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
pnsrli.h a4, a0, 3 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}

## The other sums and shifts of P on register pairs. The sums of two signed
## registers are among them: only the unsigned ones are there.
wadd a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
wsub a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
wadda a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
wsuba a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
pwsll.hs a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
pwslli.h a2, a0, 3 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
wzip8p a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
padd.dw a4, a0, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
psadd.dw a4, a0, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}

## The instructions of P next to slx, srx and the selects.
pmul.h.b01 a0, a1, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}
pabdsumu.b a0, a1, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD){{$}}

## The instructions of XEggMac.
cv.mac a0, a1, a2 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'XCVmac' (CORE-V Multiply-Accumulate) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}
wmul a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}
wmacc a2, a0, a1 # CHECK: :[[@LINE]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}

## The shift amount of nsrli, nsrai, wslli and wslai has six bits.
nsrli a4, a0, 64 # CHECK: :[[@LINE]]:15: error: immediate must be an integer in the range [0, 63]
nsrai a4, a0, -1 # CHECK: :[[@LINE]]:15: error: immediate must be an integer in the range [0, 63]
wslli a2, a0, 64 # CHECK: :[[@LINE]]:15: error: immediate must be an integer in the range [0, 63]
wslai a2, a0, -1 # CHECK: :[[@LINE]]:15: error: immediate must be an integer in the range [0, 63]

## A register pair is named by its even register.
addd a5, a0, a2 # CHECK: :[[@LINE]]:6: error: register must be even
addd a4, a1, a2 # CHECK: :[[@LINE]]:10: error: register must be even
subd a4, a0, a3 # CHECK: :[[@LINE]]:14: error: register must be even
waddau a3, a0, a1 # CHECK: :[[@LINE]]:8: error: register must be even
waddu a3, a0, a1 # CHECK: :[[@LINE]]:7: error: register must be even
wsll a3, a0, a1 # CHECK: :[[@LINE]]:6: error: register must be even
wslai a3, a0, 3 # CHECK: :[[@LINE]]:7: error: register must be even
nsra a4, a1, a2 # CHECK: :[[@LINE]]:10: error: register must be even
nsrl a4, a1, a2 # CHECK: :[[@LINE]]:10: error: register must be even
