#include "spimcore.h"


/* ALU */
/* 10 Points */
void ALU(unsigned A,unsigned B,char ALUControl,unsigned *ALUresult,char *Zero)
{
    switch (ALUControl)
    {
    case 0: // case 000, addition
            *ALUresult = A+B;
            break;

        case 1: // case 001, subtraction
            *ALUresult = A-B;
            break;

        case 2: // case 010, signed less than check
            *ALUresult = (int)A < (int)B;
            break;

        case 3: // case 011, unsigned less than check
            *ALUresult = A < B;
            break;

        case 4: // case 100, A AND B
            *ALUresult = A & B;
            break;

        case 5: // case 101, A OR B
            *ALUresult = A | B;
            break;

        case 6: // case 110, shift B 16 bits
            *ALUresult = B << 16;
            break;

        case 7: // case 111, NOT A
            *ALUresult = ~A;
            break;

        default: // default case, set ALUresult to 0
            *ALUresult = 0;
    }
    *Zero = (*ALUresult == 0); // assign *Zero here
}

/* instruction fetch */
/* 10 Points */
int instruction_fetch(unsigned PC,unsigned *Mem,unsigned *instruction)
{
    if ((PC & 3) != 0) {
        return 1; }

    *instruction = Mem[PC>>2];

    return 0;
}

/* instruction partition */
/* 10 Points */
void instruction_partition(unsigned instruction, unsigned *op, unsigned *r1,unsigned *r2, unsigned *r3, unsigned *funct, unsigned *offset, unsigned *jsec)
{
    *op = (instruction >> 26) & 0x3F;     // top 6 bits
    *r1 = (instruction >> 21) & 0x1F;     // rs
    *r2 = (instruction >> 16) & 0x1F;     // rt
    *r3 = (instruction >> 11) & 0x1F;     // rd
    *funct = instruction & 0x3F;  // last 6 bits
    *offset = instruction & 0xFFFF; // low 16 bits
    *jsec = instruction & 0x03FFFFFF;    // jump section (26 bits)
}


/* instruction decode */
/* 15 Points */
int instruction_decode(unsigned op,struct_controls *controls)
{
    // R-type
    if (op == 0x0) {
        controls->RegDst   = 1;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 7;   
        controls->MemWrite = 0;
        controls->ALUSrc   = 0;
        controls->RegWrite = 1;
        return 0;
    }

    // j
    if (op == 0x2) {
        controls->RegDst   = 2;
        controls->Jump     = 1;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 2;
        controls->ALUOp    = 0;
        controls->MemWrite = 0;
        controls->ALUSrc   = 2;
        controls->RegWrite = 0;
        return 0;
    }

    // beq
    if (op == 0x4) {
        controls->RegDst   = 2;
        controls->Jump     = 0;
        controls->Branch   = 1;
        controls->MemRead  = 0;
        controls->MemtoReg = 2;
        controls->ALUOp    = 1;  // subtract
        controls->MemWrite = 0;
        controls->ALUSrc   = 0;
        controls->RegWrite = 0;
        return 0;
    }

    // add
    if (op == 0x8) {
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 0;  // add
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        return 0;
    }

    // slt
    if (op == 0xA) {
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 2;  // signed slt
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        return 0;
    }

    // slt u
    if (op == 0xB) {
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 3;  // unsigned slt
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        return 0;
    }

    // lu
    if (op == 0xF) {
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 6;  // shift left 16
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        return 0;
    }

    // lw
    if (op == 0x23) {
        controls->RegDst   = 0;   // rt
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 1;
        controls->MemtoReg = 1;   // load from memory
        controls->ALUOp    = 0;
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        return 0;
    }

    // sw
    if (op == 0x2B) {
        controls->RegDst   = 2;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 2;
        controls->ALUOp    = 0;
        controls->MemWrite = 1;
        controls->ALUSrc   = 1;
        controls->RegWrite = 0;
        return 0;
    }

    //anything else
    return 1;
}

/* Read Register */
/* 5 Points */
void read_register(unsigned r1,unsigned r2,unsigned *Reg,unsigned *data1,unsigned *data2)
{
    *data1 = Reg[r1];
    *data2 = Reg[r2];
}


/* Sign Extend */
/* 10 Points */
void sign_extend(unsigned offset,unsigned *extended_value)
{
    if (offset & 0b1000000000000000) // check 16th bit of offset
        *extended_value = offset | 0b11111111111111110000000000000000; // if 1, extend with 16 1s
    else
        *extended_value = offset & 0b00000000000000001111111111111111; // or extend with zeros
}
/* ALU operations */
/* 10 Points */
int ALU_operations(unsigned data1,unsigned data2,unsigned extended_value,unsigned funct,char ALUOp,char ALUSrc,unsigned *ALUresult,char *Zero)
{
    switch (ALUOp){
        case 0b001000:  //add
            ALUOp = 1;
            break;
        case 0b001001:   //add
            ALUOp = 1;
            break;
        case 0b001010:   //slt un
            ALUOp = 3;
            break;
        case 0b001011:  //slt
            ALUOp = 4;
            break;
        case 0b001100: //and
            ALUOp = 5;
            break;
        case 0b001101: //or
            ALUOp = 6;
            break;
         
    case 0b000000: //r-type
        switch(funct)
        {         
            case 0b100000: //add
               ALUOp = 1;
               break;
         
            case 0b100010: //sub
               ALUOp = 2;
               break;
   
            case 0b100100: //and
               ALUOp = 5;
               break;

            case 0b100101: //or
               ALUOp = 6;
               break;
        }
        break;
    default:
        return 1;
   }
   if (ALUSrc == 1)
        ALU(data1, extended_value, ALUOp, ALUresult, Zero);
   else if (ALUSrc == 0)
        ALU(data1, data2, funct, ALUresult, Zero);
   
    return 0;
}

/* Read / Write Memory */
/* 10 Points */
int rw_memory(unsigned ALUresult,unsigned data2,char MemWrite,char MemRead,unsigned *memdata,unsigned *Mem)
{
    unsigned address = ALUresult >> 2;
   
    if (MemWrite == 1)
    {
      if (ALUresult % 4 == 0)
      {
        Mem[address] = data2;
      }
      else
       {
        return 1;
       }
    }
    if (MemRead == 1) 
    {
    if (ALUresult % 4 == 0)
      {
       *memdata = Mem[address];
      }
     else
        {
          return 1;
        }
    }
    return 0;   
}


/* Write Register */
/* 10 Points */
void write_register(unsigned r2,unsigned r3,unsigned memdata,unsigned ALUresult,char RegWrite,char RegDst,char MemtoReg,unsigned *Reg)
{
    if(RegWrite != 1){
        return;
    }
    unsigned dest;
    unsigned value;

    dest = (RegDst ==1) ? r3 : r2;

    // choose value to write:
    value = (MemtoReg == 1) ? memdata : ALUresult;

}

/* PC update */
/* 10 Points */
void PC_update(unsigned jsec,unsigned extended_value,char Branch,char Jump,char Zero,unsigned *PC)
{
    *PC += 4;

    // If branch is taken and zero signal from ALU, increment PC by offset
    if(Branch == 1 && Zero == 1)
        *PC += (extended_value << 2);

    // If given jump, upper 4 bits of PC and left shift bits of j by 2
    if(Jump == 1)
        *PC = (*PC & 0xf000000) | (jsec << 2);
}

