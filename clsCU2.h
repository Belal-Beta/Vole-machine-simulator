//
// Created by Mohamed on 11/5/2024.
//

#ifndef SHIT_CLSCU2_H
#define SHIT_CLSCU2_H

#endif //SHIT_CLSCU2_H
#pragma once
#include "clsALU.h"
#include "clsRegistres.h"

using namespace std;

class clsCU
{
public:

    static void load(string instruction , clsRegistres &Register , clsMemory &Memory)
    {
        int registerNum = clsALU::Hex_to_dec(instruction[1]);
        int address = clsALU::Hex_to_dec(instruction.substr(2, 2));
        Register.setCell(registerNum, Memory.getCell(address));
    }

    static void load(string instruction, clsRegistres &Register)
    {
        int registerNum = clsALU::Hex_to_dec(instruction[1]);
        int value = clsALU::Hex_to_dec(instruction.substr(2, 2));
        Register.setCell(registerNum, format("{:02X}", value));
    }

    static void store(string instruction, clsRegistres &Register, clsMemory &Memory)
    {
        int registerNum = clsALU::Hex_to_dec(instruction[1]);
        int address = clsALU::Hex_to_dec(instruction.substr(2, 2));
        Memory.setCell(address, Register.getCell(registerNum));
    }

    static void move(string instruction, clsRegistres &Register)
    {
        int sourceReg = clsALU::Hex_to_dec(instruction[2]);
        int destReg = clsALU::Hex_to_dec(instruction[3]);
        Register.setCell(destReg, Register.getCell(sourceReg));
    }

    static bool jump(string instruction, clsRegistres &Register,string *programCounter)
    {
        int registerNum = clsALU::Hex_to_dec(instruction[1]);
        int address = clsALU::Hex_to_dec(instruction.substr(2, 2));
        if (Register.getCell(registerNum) == Register.getCell(0)) {
            //TODO: Implement jump logic. You will need to update the program counter to address
            *programCounter = to_string(address);
        }
    }

};