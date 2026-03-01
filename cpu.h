#include <stdint.h> // uint32_t를 사용하기 위해 필요

#define WRAM_SIZE (256*1024)
enum {
    // 1. 공통 범용 레지스터 (0~15)
    R0 = 0, R1, R2, R3, R4, R5, R6, R7,
    R8, R9, R10, R11, R12,
    R13,      // SP (Stack Pointer)
    R14,      // LR (Link Register)
    PC,      // PC (Program Counter)

    // 2. FIQ 모드 전용 뱅크드 레지스터 (16~22)
    R8_FIQ, R9_FIQ, R10_FIQ, R11_FIQ, R12_FIQ, R13_FIQ, R14_FIQ,

    // 3. 각 모드별 전용 SP, LR (23~30)
    R13_SVC, R14_SVC, // Supervisor 모드
    R13_ABT, R14_ABT, // Abort 모드
    R13_IRQ, R14_IRQ, // IRQ 모드
    R13_UND, R14_UND, // Undefined 모드

    // 4. 상태 레지스터 (31~36)
    CPSR = 31,        // Current Program Status Register (현재 상태)
    SPSR_FIQ,         // Saved Program Status Register (이전 상태 저장용)
    SPSR_SVC,
    SPSR_ABT,
    SPSR_IRQ,
    SPSR_UND,

    TOTAL_REG_NUM = 37 // 총 개수 확인용
};

typedef union {
    uint32_t raw;
    struct {
        uint32_t operand : 12;
        uint32_t rd      : 4;
        uint32_t rn      : 4;
        uint32_t s_bit   : 1;
        uint32_t opcode  : 4;
        uint32_t type    : 3;
        uint32_t cond    : 4;
    } bits;
} Instruction32; // 32비트 Instruction 구현 썸모드는 아직 안함

typedef struct{

    uint32_t REG[37];
    uint8_t* RAM;
    uint8_t* ROM;
    uint8_t VRAM[96*1024];
    uint32_t PC;
    
}Virtual_CPU;

void     decode_arm (uint32_t raw_instr);
void     execute_arm(Virtual_CPU* cpu, Instruction32 instr);