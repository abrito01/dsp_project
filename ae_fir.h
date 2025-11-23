#ifndef AE_FIR_H
#define AE_FIR_H

#include "systemc.h"
#include "dff.h"
#include "mult.h"
#include "add.h"

SC_MODULE(AE_FIR)
{
    sc_in<bool>   clock;
    sc_in<bool>   reset;

    sc_in<double> u_in;   // corrupted input u(n)

    // 12 coefficients
    sc_in<double> w0;
    sc_in<double> w1;
    sc_in<double> w2;
    sc_in<double> w3;
    sc_in<double> w4;
    sc_in<double> w5;
    sc_in<double> w6;
    sc_in<double> w7;
    sc_in<double> w8;
    sc_in<double> w9;
    sc_in<double> w10;
    sc_in<double> w11;

    sc_out<double> d_hat; // filter output

    // taps for u_vec (u0 == u_in)
    sc_out<double> u1;
    sc_out<double> u2;
    sc_out<double> u3;
    sc_out<double> u4;
    sc_out<double> u5;
    sc_out<double> u6;
    sc_out<double> u7;
    sc_out<double> u8;
    sc_out<double> u9;
    sc_out<double> u10;
    sc_out<double> u11;

    // delayed samples
    sc_signal<double> u1_sig;
    sc_signal<double> u2_sig;
    sc_signal<double> u3_sig;
    sc_signal<double> u4_sig;
    sc_signal<double> u5_sig;
    sc_signal<double> u6_sig;
    sc_signal<double> u7_sig;
    sc_signal<double> u8_sig;
    sc_signal<double> u9_sig;
    sc_signal<double> u10_sig;
    sc_signal<double> u11_sig;

    // products w_k * u_k
    sc_signal<double> prod0_sig;
    sc_signal<double> prod1_sig;
    sc_signal<double> prod2_sig;
    sc_signal<double> prod3_sig;
    sc_signal<double> prod4_sig;
    sc_signal<double> prod5_sig;
    sc_signal<double> prod6_sig;
    sc_signal<double> prod7_sig;
    sc_signal<double> prod8_sig;
    sc_signal<double> prod9_sig;
    sc_signal<double> prod10_sig;
    sc_signal<double> prod11_sig;

    // adder chain
    sc_signal<double> sum0_sig;
    sc_signal<double> sum1_sig;
    sc_signal<double> sum2_sig;
    sc_signal<double> sum3_sig;
    sc_signal<double> sum4_sig;
    sc_signal<double> sum5_sig;
    sc_signal<double> sum6_sig;
    sc_signal<double> sum7_sig;
    sc_signal<double> sum8_sig;
    sc_signal<double> sum9_sig;
    sc_signal<double> sum10_sig;

    // submodules
    dff *U_dff0;
    dff *U_dff1;
    dff *U_dff2;
    dff *U_dff3;
    dff *U_dff4;
    dff *U_dff5;
    dff *U_dff6;
    dff *U_dff7;
    dff *U_dff8;
    dff *U_dff9;
    dff *U_dff10;

    mult *U_mult0;
    mult *U_mult1;
    mult *U_mult2;
    mult *U_mult3;
    mult *U_mult4;
    mult *U_mult5;
    mult *U_mult6;
    mult *U_mult7;
    mult *U_mult8;
    mult *U_mult9;
    mult *U_mult10;
    mult *U_mult11;

    add  *U_add0;
    add  *U_add1;
    add  *U_add2;
    add  *U_add3;
    add  *U_add4;
    add  *U_add5;
    add  *U_add6;
    add  *U_add7;
    add  *U_add8;
    add  *U_add9;
    add  *U_add10;

    void assign_taps();

    SC_CTOR(AE_FIR)
    {
        // delay line for u(n)
        U_dff0 = new dff("U_dff0");
        U_dff0->clock(clock);
        U_dff0->reset(reset);
        U_dff0->in_data(u_in);
        U_dff0->out_q(u1_sig);

        U_dff1 = new dff("U_dff1");
        U_dff1->clock(clock);
        U_dff1->reset(reset);
        U_dff1->in_data(u1_sig);
        U_dff1->out_q(u2_sig);

        U_dff2 = new dff("U_dff2");
        U_dff2->clock(clock);
        U_dff2->reset(reset);
        U_dff2->in_data(u2_sig);
        U_dff2->out_q(u3_sig);

        U_dff3 = new dff("U_dff3");
        U_dff3->clock(clock);
        U_dff3->reset(reset);
        U_dff3->in_data(u3_sig);
        U_dff3->out_q(u4_sig);

        U_dff4 = new dff("U_dff4");
        U_dff4->clock(clock);
        U_dff4->reset(reset);
        U_dff4->in_data(u4_sig);
        U_dff4->out_q(u5_sig);

        U_dff5 = new dff("U_dff5");
        U_dff5->clock(clock);
        U_dff5->reset(reset);
        U_dff5->in_data(u5_sig);
        U_dff5->out_q(u6_sig);

        U_dff6 = new dff("U_dff6");
        U_dff6->clock(clock);
        U_dff6->reset(reset);
        U_dff6->in_data(u6_sig);
        U_dff6->out_q(u7_sig);

        U_dff7 = new dff("U_dff7");
        U_dff7->clock(clock);
        U_dff7->reset(reset);
        U_dff7->in_data(u7_sig);
        U_dff7->out_q(u8_sig);

        U_dff8 = new dff("U_dff8");
        U_dff8->clock(clock);
        U_dff8->reset(reset);
        U_dff8->in_data(u8_sig);
        U_dff8->out_q(u9_sig);

        U_dff9 = new dff("U_dff9");
        U_dff9->clock(clock);
        U_dff9->reset(reset);
        U_dff9->in_data(u9_sig);
        U_dff9->out_q(u10_sig);

        U_dff10 = new dff("U_dff10");
        U_dff10->clock(clock);
        U_dff10->reset(reset);
        U_dff10->in_data(u10_sig);
        U_dff10->out_q(u11_sig);

        // multipliers w_k * u_k
        U_mult0 = new mult("U_mult0");
        U_mult0->in1(u_in);
        U_mult0->in2(w0);
        U_mult0->out(prod0_sig);

        U_mult1 = new mult("U_mult1");
        U_mult1->in1(u1_sig);
        U_mult1->in2(w1);
        U_mult1->out(prod1_sig);

        U_mult2 = new mult("U_mult2");
        U_mult2->in1(u2_sig);
        U_mult2->in2(w2);
        U_mult2->out(prod2_sig);

        U_mult3 = new mult("U_mult3");
        U_mult3->in1(u3_sig);
        U_mult3->in2(w3);
        U_mult3->out(prod3_sig);

        U_mult4 = new mult("U_mult4");
        U_mult4->in1(u4_sig);
        U_mult4->in2(w4);
        U_mult4->out(prod4_sig);

        U_mult5 = new mult("U_mult5");
        U_mult5->in1(u5_sig);
        U_mult5->in2(w5);
        U_mult5->out(prod5_sig);

        U_mult6 = new mult("U_mult6");
        U_mult6->in1(u6_sig);
        U_mult6->in2(w6);
        U_mult6->out(prod6_sig);

        U_mult7 = new mult("U_mult7");
        U_mult7->in1(u7_sig);
        U_mult7->in2(w7);
        U_mult7->out(prod7_sig);

        U_mult8 = new mult("U_mult8");
        U_mult8->in1(u8_sig);
        U_mult8->in2(w8);
        U_mult8->out(prod8_sig);

        U_mult9 = new mult("U_mult9");
        U_mult9->in1(u9_sig);
        U_mult9->in2(w9);
        U_mult9->out(prod9_sig);

        U_mult10 = new mult("U_mult10");
        U_mult10->in1(u10_sig);
        U_mult10->in2(w10);
        U_mult10->out(prod10_sig);

        U_mult11 = new mult("U_mult11");
        U_mult11->in1(u11_sig);
        U_mult11->in2(w11);
        U_mult11->out(prod11_sig);

        // adder chain
        U_add0 = new add("U_add0");
        U_add0->in1(prod0_sig);
        U_add0->in2(prod1_sig);
        U_add0->out(sum0_sig);

        U_add1 = new add("U_add1");
        U_add1->in1(sum0_sig);
        U_add1->in2(prod2_sig);
        U_add1->out(sum1_sig);

        U_add2 = new add("U_add2");
        U_add2->in1(sum1_sig);
        U_add2->in2(prod3_sig);
        U_add2->out(sum2_sig);

        U_add3 = new add("U_add3");
        U_add3->in1(sum2_sig);
        U_add3->in2(prod4_sig);
        U_add3->out(sum3_sig);

        U_add4 = new add("U_add4");
        U_add4->in1(sum3_sig);
        U_add4->in2(prod5_sig);
        U_add4->out(sum4_sig);

        U_add5 = new add("U_add5");
        U_add5->in1(sum4_sig);
        U_add5->in2(prod6_sig);
        U_add5->out(sum5_sig);

        U_add6 = new add("U_add6");
        U_add6->in1(sum5_sig);
        U_add6->in2(prod7_sig);
        U_add6->out(sum6_sig);

        U_add7 = new add("U_add7");
        U_add7->in1(sum6_sig);
        U_add7->in2(prod8_sig);
        U_add7->out(sum7_sig);

        U_add8 = new add("U_add8");
        U_add8->in1(sum7_sig);
        U_add8->in2(prod9_sig);
        U_add8->out(sum8_sig);

        U_add9 = new add("U_add9");
        U_add9->in1(sum8_sig);
        U_add9->in2(prod10_sig);
        U_add9->out(sum9_sig);

        U_add10 = new add("U_add10");
        U_add10->in1(sum9_sig);
        U_add10->in2(prod11_sig);
        U_add10->out(sum10_sig);

        SC_METHOD(assign_taps);
        sensitive << u1_sig << u2_sig << u3_sig << u4_sig << u5_sig
                  << u6_sig << u7_sig << u8_sig << u9_sig << u10_sig << u11_sig
                  << sum10_sig;
    }
};

#endif
