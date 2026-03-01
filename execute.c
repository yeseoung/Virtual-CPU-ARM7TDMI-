#include <stdio.h>

#include "cpu.h"

void execute_arm(Virtual_CPU* cpu, Instruction32 instr) {
    switch (instr.bits.opcode)
    {
    case 0xD:{ //MOV
        cpu->REG[instr.bits.rn] = instr.bits.operand;
        printf("Executed MOV: R%d = %d\n", instr.bits.rd, instr.bits.operand);
        break;
    }
    case 0x2:{//SUB
        cpu->REG[instr.bits.rd] = cpu->REG[instr.bits.rn] - instr.bits.operand;
        printf("Executed SUB: R%d = R%d - %d\n", instr.bits.rd, instr.bits.rn, instr.bits.operand);
        break;
    }
    case 0x4:{//ADD
        cpu->REG[instr.bits.rd] = cpu->REG[instr.bits.rn] + instr.bits.operand;
        printf("Executed ADD: R%d = R%d + %d\n", instr.bits.rd, instr.bits.rn, instr.bits.operand);
        break;
    }
    default:
        break;
    }
}