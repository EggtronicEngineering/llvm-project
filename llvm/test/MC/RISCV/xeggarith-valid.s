# RUN: llvm-mc %s -triple=riscv32 -mattr=+xeggarith -M no-aliases -show-encoding \
# RUN:     | FileCheck -check-prefixes=CHECK-ASM,CHECK-ASM-AND-OBJ %s
# RUN: llvm-mc -filetype=obj -triple=riscv32 -mattr=+xeggarith < %s \
# RUN:     | llvm-objdump --mattr=+xeggarith -M no-aliases -d -r --no-print-imm-hex - \
# RUN:     | FileCheck --check-prefixes=CHECK-ASM-AND-OBJ %s
# RUN: llvm-mc %s -triple=riscv32 -mattr=+xeggarith \
# RUN:     | FileCheck -check-prefix=CHECK-ALIAS %s
# RUN: not llvm-mc -triple=riscv32 %s 2>&1 \
# RUN:     | FileCheck -check-prefix=CHECK-NO-EXT %s

## XEggArith is the 64-bit arithmetic of the Eggtronic Peregrine core: sums of
## register pairs, sums of two registers into a pair, and shifts of a pair
## into one register, all with the P encodings. The encodings checked here are
## the words the core decodes. The first use of each mnemonic has the operands
## of the directed ISA test of the core, where the same word is written as a
## raw .insn, quoted in the comment.

## A register pair is named by its even register. Where the pair is a source
## of a narrowing shift, or the destination of waddau and wsubau, the encoding
## holds the pair number and a fixed 1 in the low bit of the register field,
## so the raw form names the odd register.

## .insn r 0x1b, 0x6, 0x43, a4, a0, a2
# CHECK-ASM-AND-OBJ: addd a4, a0, a2
# CHECK-ASM: encoding: [0x1b,0x67,0xc5,0x86]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic on Register Pairs){{$}}
addd a4, a0, a2

## .insn r 0x1b, 0x6, 0x63, a4, a0, a2
# CHECK-ASM-AND-OBJ: subd a4, a0, a2
# CHECK-ASM: encoding: [0x1b,0x67,0xc5,0xc6]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic on Register Pairs){{$}}
subd a4, a0, a2

## negd is subd from the zero pair.
# CHECK-ASM-AND-OBJ: subd a4, zero, a2
# CHECK-ASM: encoding: [0x1b,0x67,0xc0,0xc6]
# CHECK-ALIAS: negd a4, a2
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic on Register Pairs){{$}}
negd a4, a2

## .insn r 0x1b, 0x2, 0x0d, a3, a0, a1
# CHECK-ASM-AND-OBJ: waddau a2, a0, a1
# CHECK-ASM: encoding: [0x9b,0x26,0xb5,0x1a]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic on Register Pairs){{$}}
waddau a2, a0, a1

## .insn r 0x1b, 0x2, 0x2d, a3, a0, a1
# CHECK-ASM-AND-OBJ: wsubau a2, a0, a1
# CHECK-ASM: encoding: [0x9b,0x26,0xb5,0x5a]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic on Register Pairs){{$}}
wsubau a2, a0, a1

## .insn i 0x1b, 0x4, a4, a1, 0x040 + 17
# CHECK-ASM-AND-OBJ: nsrli a4, a0, 17
# CHECK-ASM: encoding: [0x1b,0xc7,0x15,0x05]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic on Register Pairs){{$}}
nsrli a4, a0, 17

## .insn i 0x1b, 0x4, a4, a1, 0x440 + 17
# CHECK-ASM-AND-OBJ: nsrai a4, a0, 17
# CHECK-ASM: encoding: [0x1b,0xc7,0x15,0x45]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic on Register Pairs){{$}}
nsrai a4, a0, 17

## .insn r 0x1b, 0x4, 0x27, a4, a1, a2
# CHECK-ASM-AND-OBJ: nsra a4, a0, a2
# CHECK-ASM: encoding: [0x1b,0xc7,0xc5,0x4e]
# CHECK-NO-EXT: :[[@LINE+1]]:1: error: instruction requires the following: 'Base P' (Packed SIMD) or 'XEggArith' (Eggtronic 64-bit Arithmetic on Register Pairs){{$}}
nsra a4, a0, a2

## Other operands: the zero pair, the last registers and the ends of the
## shift amount.
# CHECK-ASM-AND-OBJ: addd zero, zero, zero
# CHECK-ASM: encoding: [0x1b,0x60,0x00,0x86]
addd zero, zero, zero
# CHECK-ASM-AND-OBJ: nsrli a0, t3, 63
# CHECK-ASM: encoding: [0x1b,0xc5,0xfe,0x07]
nsrli a0, t3, 63
# CHECK-ASM-AND-OBJ: nsrli a0, zero, 0
# CHECK-ASM: encoding: [0x1b,0xc5,0x00,0x04]
nsrli a0, zero, 0
