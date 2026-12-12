# RUN: llvm-mc %s -triple=riscv32 -mattr=+xeggmac -M no-aliases -show-encoding \
# RUN:     | FileCheck -check-prefixes=CHECK-ASM,CHECK-ASM-AND-OBJ %s
# RUN: llvm-mc -filetype=obj -triple=riscv32 -mattr=+xeggmac < %s \
# RUN:     | llvm-objdump --mattr=+xeggmac -M no-aliases -d -r - \
# RUN:     | FileCheck --check-prefixes=CHECK-ASM-AND-OBJ %s
# RUN: not llvm-mc -triple=riscv32 %s 2>&1 \
# RUN:     | FileCheck -check-prefix=CHECK-NO-EXT %s

## XEggMac is the multiply-accumulate set of the Eggtronic Peregrine core:
## cv.mac and cv.msu with the XCVmac encodings, and the widening multiplies and
## multiply-accumulates of P with the P encodings. The encodings checked here
## are the words the core decodes. The first use of each mnemonic has the
## operands of the directed ISA test of the core, where the same word is
## written as a raw .insn, quoted in the comment.

## .insn r 0x2b, 0x3, 0x48, a0, a1, a2
# CHECK-ASM-AND-OBJ: cv.mac a0, a1, a2
# CHECK-ASM: encoding: [0x2b,0xb5,0xc5,0x90]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'XCVmac' (CORE-V Multiply-Accumulate) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}
cv.mac a0, a1, a2

## .insn r 0x2b, 0x3, 0x49, a0, a1, a2
# CHECK-ASM-AND-OBJ: cv.msu a0, a1, a2
# CHECK-ASM: encoding: [0x2b,0xb5,0xc5,0x92]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'XCVmac' (CORE-V Multiply-Accumulate) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}
cv.msu a0, a1, a2

## The destination of the widening instructions is a register pair, named by
## its even register. The encoding holds the pair number and a fixed 1 in the
## low bit of the rd field, so the raw form names the odd register.

## .insn r 0x1b, 0x2, 0x11, a3, a0, a1
# CHECK-ASM-AND-OBJ: wmul a2, a0, a1
# CHECK-ASM: encoding: [0x9b,0x26,0xb5,0x22]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}
wmul a2, a0, a1

## .insn r 0x1b, 0x2, 0x19, a3, a0, a1
# CHECK-ASM-AND-OBJ: wmulu a2, a0, a1
# CHECK-ASM: encoding: [0x9b,0x26,0xb5,0x32]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}
wmulu a2, a0, a1

## .insn r 0x1b, 0x2, 0x31, a3, a0, a1
# CHECK-ASM-AND-OBJ: wmulsu a2, a0, a1
# CHECK-ASM: encoding: [0x9b,0x26,0xb5,0x62]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}
wmulsu a2, a0, a1

## .insn r 0x1b, 0x2, 0x15, a3, a0, a1
# CHECK-ASM-AND-OBJ: wmacc a2, a0, a1
# CHECK-ASM: encoding: [0x9b,0x26,0xb5,0x2a]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}
wmacc a2, a0, a1

## .insn r 0x1b, 0x2, 0x1d, a3, a0, a1
# CHECK-ASM-AND-OBJ: wmaccu a2, a0, a1
# CHECK-ASM: encoding: [0x9b,0x26,0xb5,0x3a]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}
wmaccu a2, a0, a1

## .insn r 0x1b, 0x2, 0x35, a3, a0, a1
# CHECK-ASM-AND-OBJ: wmaccsu a2, a0, a1
# CHECK-ASM: encoding: [0x9b,0x26,0xb5,0x6a]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggMac' (Eggtronic Multiply-Accumulate){{$}}
wmaccsu a2, a0, a1

## Other operands: the zero pair as destination, and the last registers.
# CHECK-ASM-AND-OBJ: wmul zero, a0, a1
# CHECK-ASM: encoding: [0x9b,0x20,0xb5,0x22]
wmul zero, a0, a1
# CHECK-ASM-AND-OBJ: wmul t3, t5, t6
# CHECK-ASM: encoding: [0x9b,0x2e,0xff,0x23]
wmul t3, t5, t6
