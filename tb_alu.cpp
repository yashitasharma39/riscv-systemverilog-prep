#include <iostream>
#include "Valu.h"
#include "verilated.h"
#include "verilated_vcd_c.h"

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    Valu* dut = new Valu;

    Verilated::traceEverOn(true);
    VerilatedVcdC* tfp = new VerilatedVcdC;
    dut->trace(tfp, 99);
    tfp->open("alu.vcd");

    // Test 1: 15 + 10 = 25
    dut->a = 15; dut->b = 10; dut->alu_op = 0;
    dut->eval(); tfp->dump(10);
    std::cout << "ADD: 15 + 10 = " << dut->result << std::endl;

    // Test 2: 15 - 15 = 0 (Zero flag should be 1)
    dut->a = 15; dut->b = 15; dut->alu_op = 1;
    dut->eval(); tfp->dump(20);
    std::cout << "SUB: 15 - 15 = " << dut->result << " | Zero=" << (int)dut->zero << std::endl;

    // Test 3: -5 < 10 (SLT should be 1)
    dut->a = -5; dut->b = 10; dut->alu_op = 4;
    dut->eval(); tfp->dump(30);
    std::cout << "SLT: -5 < 10 = " << dut->result << std::endl;

    tfp->close();
    delete dut;
    return 0;
}
