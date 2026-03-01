#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "cpu.h"

int main() {
    Virtual_CPU CPU_INSTANCE = {0};//본체 초기화
    CPU_INSTANCE.RAM = (uint8_t*)calloc(256*1024,sizeof(uint8_t));//가상CPU용 램할당
    Virtual_CPU* CPU = &CPU_INSTANCE;//본체주소포인터
    CPU->PC = 0; // PC 초기화

    uint32_t PROGRAM[] = {0xE2810005,0x42810005};// 프로그램
    int PS = sizeof(PROGRAM) / sizeof(uint32_t); // 프로그램 사이즈
    
    //램에 프로그램 패치
    for (int i = 0; i < PS; i++) {
        *(uint32_t*)&CPU->RAM[i * 4] = PROGRAM[i];
    }

    while (CPU->PC < PS * 4) {
        // [FETCH]
        uint32_t raw_instr = *(uint32_t*)&CPU->RAM[CPU->PC];

        // [DECODE] :: Instruction32 구조체를 사용하여 비트 해석
        Instruction32 instr;
        instr.raw = raw_instr;
        
        printf("\n[PC: 0x%02X]\nFetch: 0x%08X opcode : 0x%X\n", CPU->PC, raw_instr, instr.bits.opcode);

        // [EXECUTE] :: switch-case가 들어있는 함수 호출
        execute_arm(CPU, instr);

        // [NEXT] PC 증가
        CPU->PC += 4;
    }
    free(CPU_INSTANCE.RAM);
    return 0;

}
