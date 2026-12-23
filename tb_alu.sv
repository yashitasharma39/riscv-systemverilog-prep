module tb_alu;
    logic [31:0] a, b, result;
    logic [2:0]  alu_op;
    logic        zero;

    alu dut (.*);

    initial begin
        $dumpfile("alu.vcd");
        $dumpvars(0, tb_alu);

        a = 15; b = 10; alu_op = 3'b000; #10;
        $display("ADD: 15 + 10 = %0d", result);

        a = 15; b = 15; alu_op = 3'b001; #10;
        $display("SUB: 15 - 15 = %0d | Zero=%0b", result, zero);

        a = -5; b = 10; alu_op = 3'b100; #10;
        $display("SLT: -5 < 10 = %0d", result);

        $finish;
    end
endmodule
EOF
 
