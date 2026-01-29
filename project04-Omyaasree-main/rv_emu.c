#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rv_emu.h"
#include "bits.h"

#define DEBUG 0

static void unsupported(char *s, uint32_t n) {
    printf("unsupported %s 0x%x\n", s, n);
    exit(-1);
}

static uint32_t get_opcode(uint32_t iw) {
    return get_bits(iw, 0, 7);
}

static uint32_t get_rd(uint32_t iw) {
    return get_bits(iw, 7, 5);
}

static uint32_t get_funct3(uint32_t iw) {
    return get_bits(iw, 12, 3);
}

static uint32_t get_funct7(uint32_t iw) {
    return get_bits(iw, 25, 7);
}

static uint32_t get_rs1(uint32_t iw) {
    return get_bits(iw, 15, 5);
}

static uint32_t get_rs2(uint32_t iw) {
    return get_bits(iw, 20, 5);
}

void emu_r_type(struct rv_state *rsp, uint32_t iw) {
    uint32_t rd = get_rd(iw);
    uint32_t rs1 = get_rs1(iw);
    uint32_t rs2 = get_rs2(iw);
    uint32_t funct3 = get_funct3(iw);
    uint32_t funct7 = get_funct7(iw);
    uint32_t opcode = get_opcode(iw);
    rsp->analysis.i_count++;  // increment instruction count
    rsp->analysis.ir_count++;


    if (opcode == 0x33) { // 64-bit R-type
        if (funct3 == 0b000 && funct7 == 0b0000000) { // ADD
            rsp->regs[rd] = rsp->regs[rs1] + rsp->regs[rs2];
        } else if (funct3 == 0b000 && funct7 == 0b0100000) { // SUB
            rsp->regs[rd] = rsp->regs[rs1] - rsp->regs[rs2];
        } else if (funct3 == 0b000 && funct7 == 0b0000001) { // MUL
            rsp->regs[rd] = rsp->regs[rs1] * rsp->regs[rs2];
        } else if (funct3 == 0b001 && funct7 == 0b0000000) { // SLL
            rsp->regs[rd] = rsp->regs[rs1] << (rsp->regs[rs2] & 0x3F);
        } else if (funct3 == 0b101 && funct7 == 0b0000000) { // SRL
            rsp->regs[rd] = rsp->regs[rs1] >> (rsp->regs[rs2] & 0x3F);
        } else if (funct3 == 0b111 && funct7 == 0b0000000) { // AND
            rsp->regs[rd] = rsp->regs[rs1] & rsp->regs[rs2];
        } else {
            unsupported("R-type instruction", opcode);
        }
    } else {
        unsupported("Unknown opcode", opcode);
    }

    rsp->pc += 4;
}

void emu_rw_type(struct rv_state *rsp, uint32_t iw) {
    uint32_t rd = get_rd(iw);
    uint32_t rs1 = get_rs1(iw);
    uint32_t rs2 = get_rs2(iw);
    uint32_t funct3 = get_funct3(iw);
    uint32_t funct7 = get_funct7(iw);

    rsp->analysis.i_count++;
    rsp->analysis.ir_count++;

    if (funct3 == 0b000 && funct7 == 0b0000000) { // ADDW
        rsp->regs[rd] = (int64_t)(int32_t)(rsp->regs[rs1] + rsp->regs[rs2]);
    } else if (funct3 == 0b000 && funct7 == 0b0100000) { // SUBW
        rsp->regs[rd] = (int64_t)(int32_t)(rsp->regs[rs1] - rsp->regs[rs2]);
    } else if (funct3 == 0b001 && funct7 == 0b0000000) { // SLLW
        rsp->regs[rd] = (int64_t)(int32_t)(rsp->regs[rs1] << (rsp->regs[rs2] & 0x1F));
    } else if (funct3 == 0b101 && funct7 == 0b0000000) { // SRLW
        rsp->regs[rd] = (int64_t)(int32_t)((uint32_t)rsp->regs[rs1] >> (rsp->regs[rs2] & 0x1F));
    } else if (funct3 == 0b101 && funct7 == 0b0100000) { // SRAW
        rsp->regs[rd] = (int64_t)(int32_t)((int32_t)rsp->regs[rs1] >> (rsp->regs[rs2] & 0x1F));
    } else {
        unsupported("RW-type instruction", funct3);
    }

    rsp->pc += 4;
}


void emu_b_type(struct rv_state *rsp, uint32_t iw) {
    rsp->analysis.i_count++;  // increment instruction count

    uint32_t rs1 = get_rs1(iw);
    uint32_t rs2 = get_rs2(iw);
    uint32_t funct3 = get_funct3(iw);

    int64_t imm = sign_extend(
        (get_bits(iw,31,1)<<12) |
        (get_bits(iw,7,1)<<11) |
        (get_bits(iw,25,6)<<5) |
        (get_bits(iw,8,4)<<1), 13);

    bool take = false;
    if (funct3 == 0b101) {  // BGE (signed)
        take = ((int64_t)rsp->regs[rs1] >= (int64_t)rsp->regs[rs2]);
    } else if (funct3 == 0b100) {   // BLT (signed)
        take = ((int64_t)rsp->regs[rs1] < (int64_t)rsp->regs[rs2]);
    } else if (funct3 == 0b000) {   // BEQ
        take = rsp->regs[rs1] == rsp->regs[rs2];
    } else if (funct3 == 0b001) {   // BNE
        take = rsp->regs[rs1] != rsp->regs[rs2];   
    } else {
        unsupported("B-type funct3", funct3);
    }
    
    if (take) {
        rsp->pc += imm;
        rsp->analysis.b_taken++;
    } else {
        rsp->pc += 4;
        rsp->analysis.b_not_taken++;
    }

}


void emu_itype(struct rv_state *rsp, uint32_t iw) {
    rsp->analysis.i_count++;   // increment total instruction count
    rsp->analysis.ir_count++;  // increment R/I-type count
    uint32_t rd = get_rd(iw);
    uint32_t rs1 = get_rs1(iw);
    uint32_t funct3 = get_funct3(iw);
    int64_t imm = sign_extend(get_bits(iw, 20, 12), 12);

    // SRLI (funct3 = 101, funct7 = 0b0000000)
    if (funct3 == 0b101) {
        rsp->regs[rd] = ((uint64_t) rsp->regs[rs1]) >> (imm & 0x3F);
        
    } else if(funct3 == 0b000) {       // ADDI
        rsp->regs[rd] = rsp->regs[rs1] + imm; 
        
    } else {
        unsupported("I-type funct3", funct3);
    }

    rsp->pc += 4;
}


void emu_s_type(struct rv_state *rsp, uint32_t iw) {

    rsp->analysis.i_count++;   // increment instruction count
    rsp->analysis.st_count++;  // increment store count
    uint32_t rs1 = get_rs1(iw);
    uint32_t rs2 = get_rs2(iw);
    uint32_t funct3 = get_funct3(iw); 

    int64_t imm = (get_bits(iw, 25, 7) << 5) | get_bits(iw, 7, 5);
    imm = sign_extend(imm, 12);

    uint64_t addr = rsp->regs[rs1] + imm;

    if (funct3 == 0b000) {          // SB
        *(int8_t*)addr = rsp->regs[rs2] & 0xFF;
    } else if (funct3 == 0b011) {   // SD
        *(int64_t*)addr = rsp->regs[rs2];
    } else if (funct3 == 0b010) {   // SW
        *(int32_t*)addr = rsp->regs[rs2] & 0xFFFFFFFF;
    } else {
        unsupported("S-type funct3", funct3);
    }

    rsp->pc += 4;
}


void emu_j_type(struct rv_state *rsp, uint32_t iw) {

    rsp->analysis.i_count++;  // increment instruction count
    rsp->analysis.j_count++;  // increment jump count
    uint32_t rd = get_rd(iw);
    // J-type immediate layout: imm[20|10:1|11|19:12]
    int64_t imm = sign_extend(
        (get_bits(iw,31,1) << 20) |
        (get_bits(iw,21,10) << 1) |
        (get_bits(iw,20,1) << 11) |
        (get_bits(iw,12,8) << 12), 21);

    if (rd != 0) {
        rsp->regs[rd] = rsp->pc + 4;
    }

    rsp->pc = rsp->pc + imm;
}


void emu_i_load(struct rv_state *rsp, uint32_t iw) {
    rsp->analysis.i_count++;   

    rsp->analysis.ld_count++;
    uint32_t rd = get_rd(iw);
    uint32_t rs1 = get_rs1(iw);
    uint32_t funct3 = get_funct3(iw);  

    int64_t imm = sign_extend(get_bits(iw, 20, 12), 12);
    uint64_t addr = rsp->regs[rs1] + imm;

    if (funct3 == 0b000) {          // LB
        rsp->regs[rd] = *(int8_t*)addr;
    } else if (funct3 == 0b011) {   // LD
        rsp->regs[rd] = *(int64_t*)addr;
    } else if (funct3 == 0b010) {   // LW
        rsp->regs[rd] = *(int32_t*)addr;
    } else {
        unsupported("I-load funct3", funct3);
    }

    rsp->pc += 4;
}


void emu_jalr(struct rv_state *rsp, uint32_t iw) {
    rsp->analysis.i_count++;   // count this instruction
    rsp->analysis.j_count++;   // count as a jump (JALR)
    uint32_t rd = get_rd(iw);            // destination register
    uint32_t rs1 = get_rs1(iw);          // base register
    int64_t imm = sign_extend(get_bits(iw, 20, 12), 12);

    if (rd != 0) {
        rsp->regs[rd] = rsp->pc + 4;
    }

    uint64_t target = rsp->regs[rs1] + imm;
    target &= ~1ULL;   // ensure least-significant bit is zero
    rsp->pc = target;
}

static void rv_one(struct rv_state *state) {
    //uint32_t iw  = *((uint32_t*) state->pc);
    uint32_t iw = cache_lookup(&state->i_cache, (uint64_t) state->pc);

    uint32_t opcode = get_bits(iw, 0, 7);


#if DEBUG
    printf("iw: %08x\n", iw);
#endif

    switch (opcode) {
        case FMT_R:
            emu_r_type(state, iw);
            break;
        case FMT_I_JALR:
            emu_jalr(state, iw);
            break;
        case FMT_I_ARITH:
            emu_itype(state, iw);
            break;
        case FMT_SB:
            emu_b_type(state, iw);
            break;
        case FMT_S:
            emu_s_type(state, iw);
            break;
        case FMT_I_LOAD:
            emu_i_load(state, iw); 
            break;
        case FMT_UJ:
            emu_j_type(state, iw);
            break;
        case FMT_RW:
            emu_rw_type(state, iw);
            break;
    
        default:
            unsupported("Unknown opcode: ", opcode);
    }
}

void rv_init(struct rv_state *state, uint32_t *target, 
             uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    state->pc = (uint64_t) target;
    state->regs[RV_A0] = a0;
    state->regs[RV_A1] = a1;
    state->regs[RV_A2] = a2;
    state->regs[RV_A3] = a3;

    state->regs[RV_ZERO] = 0;  // zero is always 0  (:
    state->regs[RV_RA] = RV_STOP;
    state->regs[RV_SP] = (uint64_t) &state->stack[STACK_SIZE];

    memset(&state->analysis, 0, sizeof(struct rv_analysis_st));
    cache_init(&state->i_cache);
}

uint64_t rv_emulate(struct rv_state *state) {
    while (state->pc != RV_STOP) {
        rv_one(state);
    }
    return state->regs[RV_A0];
}

static void print_pct(char *fmt, int numer, int denom) {
    double pct = 0.0;

    if (denom)
        pct = (double) numer / (double) denom * 100.0;
    printf(fmt, numer, pct);
}

void rv_print(struct rv_analysis_st *a) {
    int b_total = a->b_taken + a->b_not_taken;

    printf("=== Analysis\n");
    print_pct("Instructions Executed  = %d\n", a->i_count, a->i_count);
    print_pct("R-type + I-type        = %d (%.2f%%)\n", a->ir_count, a->i_count);
    print_pct("Loads                  = %d (%.2f%%)\n", a->ld_count, a->i_count);
    print_pct("Stores                 = %d (%.2f%%)\n", a->st_count, a->i_count);    
    print_pct("Jumps/JAL/JALR         = %d (%.2f%%)\n", a->j_count, a->i_count);
    print_pct("Conditional branches   = %d (%.2f%%)\n", b_total, a->i_count);
    print_pct("  Branches taken       = %d (%.2f%%)\n", a->b_taken, b_total);
    print_pct("  Branches not taken   = %d (%.2f%%)\n", a->b_not_taken, b_total);
}
