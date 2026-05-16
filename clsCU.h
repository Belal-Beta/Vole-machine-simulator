//
// Created by Mohamed on 11/4/2024.
//

#ifndef SHIT_CLSCU_H
#define SHIT_CLSCU_H

#endif //SHIT_CLSCU_H

#include "clsALU.h"
#include "clsRegistres.h"

using namespace std;

class clsCU
{
private:


public:

    static void load(int IndexRegister, int IndexMemory, clsRegistres &Register, clsMemory &Memory)
    {
        Register.registers[IndexRegister] = Memory.memory[IndexMemory];
    }

    static void load(int IndexRegister , string Value , clsRegistres &Register)
    {
        Register.registers[IndexRegister] = Value;
    }

    static void store(int IndexRegister , int IndexMemory , clsRegistres &Register , clsMemory &Memory)
    {
        if (IndexMemory == 0) {
            clsRegistres::displayOnScreen(Register.registers[IndexRegister]);
        } else {
            Memory.memory[IndexMemory] = Register.registers[IndexRegister];
        }
    }

    static void move(int IndexRegister1 , int IndexRegister2 , clsRegistres &Register)
    {
        Register.registers[IndexRegister2] = Register.registers[IndexRegister1];
    }

    static bool jump(int IndexRegister, int JumpAddress, clsRegistres &Register, int &programCounter)
    {
        if (Register.registers[IndexRegister] == Register.registers[0]) {
            programCounter = JumpAddress;
            return true;
        }

        return false;
    }

    static void jump(int IndexRegister, int JumpAddress, clsRegistres &Register, int &programCounter , bool NumTwo)
    {
        if (Register.registers[IndexRegister] > Register.registers[0]) {
            cout << (clsALU::Hex_to_dec_2sComplement(Register.registers[IndexRegister]) ) << endl;
        }

    }

    static string hex_To_Binary(string& hex) {
        unsigned int num = stoul(hex, nullptr, 16);
        bitset<8> binary(num);
        return binary.to_string();
    }

    static string rotateRight(string& binary, int steps) {
        int bitSize = binary.size();
        steps = steps % bitSize;
        return binary.substr(bitSize - steps) + binary.substr(0, bitSize - steps);
    }

    static void processRegisters(vector<string>& registers, int steps) {
        for (auto & reg : registers) {
            string binary =hex_To_Binary(reg);
            binary = rotateRight(binary, steps);
            reg = binary;
        }
    }

    static bool isValid_Address(string address) {
        for (char c : address) {
            if ( !((toupper(c) - 'A' >= 0 && toupper(c) - 'A' <= 25) || (toupper(c) - '0' >= 0 && toupper(c) - '0' <= 9)) ) {
                return false;
            }
        }
        return true;
    }

};