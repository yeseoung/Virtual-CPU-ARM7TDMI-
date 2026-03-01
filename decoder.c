#include <stdio.h>
#include <stdint.h>
#include "cpu.h"

// 32비트 명령어를 해석해서 출력하는 함수
void decode_arm(uint32_t raw_instr) {
    Instruction32 instr;
    instr.raw = raw_instr;
    printf("=== Decoding ARM Instruction: 0x%08X ===\n", instr.raw);
    printf("Condition (cond)  : 0x%X\n", instr.bits.cond);
    printf("Type              : %d\n",   instr.bits.type);
    printf("Opcode           : 0x%X\n", instr.bits.opcode);
    printf("Source Reg (rn)  : R%d\n",  instr.bits.rn);
    printf("Dest Reg (rd)    : R%d\n",  instr.bits.rd);
    printf("Operand/Imm      : 0x%03X\n", instr.bits.operand);
    printf("S-bit            : %d\n",   instr.bits.s_bit);
    printf("-------------------------------------------\n");
}