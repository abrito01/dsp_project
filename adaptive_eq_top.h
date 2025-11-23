#ifndef ADAPTIVE_EQ_TOP_H
#define ADAPTIVE_EQ_TOP_H

#include "systemc.h"
#include "ae_fir.h"
#include "delay_line.h"
#include "sub.h"
#include "CoeffUpdateCell.h"

SC_MODULE(AdaptiveEQ)
{
    sc_in<bool>   clock;
    sc_in<bool>   reset;
    sc_in<double> d_in;    // training sequence d(n)
    sc_in<double> u_in;    // corrupted sequence u(n)
    sc_in<double> mu;      // LMS step size

    sc_out<double> d_hat_out; // filter output
    sc_out<double> e_out;     // error

    // final coefficients
    sc_out<double> w0_out;
    sc_out<double> w1_out;
    sc_out<double> w2_out;
    sc_out<double> w3_out;
    sc_out<double> w4_out;
    sc_out<double> w5_out;
    sc_out<double> w6_out;
    sc_out<double> w7_out;
    sc_out<double> w8_out;
    sc_out<double> w9_out;
    sc_out<double> w10_out;
    sc_out<double> w11_out;

    // internal -----------------
    sc_signal<double> d_mid_sig;
    sc_signal<double> d_hat_sig;
    sc_signal<double> e_sig;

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

    sc_signal<double> w0_sig;
    sc_signal<double> w1_sig;
    sc_signal<double> w2_sig;
    sc_signal<double> w3_sig;
    sc_signal<double> w4_sig;
    sc_signal<double> w5_sig;
    sc_signal<double> w6_sig;
    sc_signal<double> w7_sig;
    sc_signal<double> w8_sig;
    sc_signal<double> w9_sig;
    sc_signal<double> w10_sig;
    sc_signal<double> w11_sig;

    AE_FIR          *U_fir;
    DelayLine       *U_delay;
    sub             *U_err;
    CoeffUpdateCell *U_cu0;
    CoeffUpdateCell *U_cu1;
    CoeffUpdateCell *U_cu2;
    CoeffUpdateCell *U_cu3;
    CoeffUpdateCell *U_cu4;
    CoeffUpdateCell *U_cu5;
    CoeffUpdateCell *U_cu6;
    CoeffUpdateCell *U_cu7;
    CoeffUpdateCell *U_cu8;
    CoeffUpdateCell *U_cu9;
    CoeffUpdateCell *U_cu10;
    CoeffUpdateCell *U_cu11;

    void assign_outputs();

    SC_CTOR(AdaptiveEQ)
    {
        // adaptive FIR
        U_fir = new AE_FIR("U_fir");
        U_fir->clock(clock);
        U_fir->reset(reset);
        U_fir->u_in(u_in);

        U_fir->w0(w0_sig);
        U_fir->w1(w1_sig);
        U_fir->w2(w2_sig);
        U_fir->w3(w3_sig);
        U_fir->w4(w4_sig);
        U_fir->w5(w5_sig);
        U_fir->w6(w6_sig);
        U_fir->w7(w7_sig);
        U_fir->w8(w8_sig);
        U_fir->w9(w9_sig);
        U_fir->w10(w10_sig);
        U_fir->w11(w11_sig);

        U_fir->d_hat(d_hat_sig);

        U_fir->u1(u1_sig);
        U_fir->u2(u2_sig);
        U_fir->u3(u3_sig);
        U_fir->u4(u4_sig);
        U_fir->u5(u5_sig);
        U_fir->u6(u6_sig);
        U_fir->u7(u7_sig);
        U_fir->u8(u8_sig);
        U_fir->u9(u9_sig);
        U_fir->u10(u10_sig);
        U_fir->u11(u11_sig);

        // delay line for d(n)
        U_delay = new DelayLine("U_delay");
        U_delay->clock(clock);
        U_delay->reset(reset);
        U_delay->d_in(d_in);
        U_delay->d_mid(d_mid_sig);

        // error computation e(n) = d_mid - d_hat
        U_err = new sub("U_err");
        U_err->in1(d_mid_sig);
        U_err->in2(d_hat_sig);
        U_err->out(e_sig);

        // coefficient update cells
        U_cu0 = new CoeffUpdateCell("U_cu0");
        U_cu0->clock(clock);
        U_cu0->reset(reset);
        U_cu0->mu(mu);
        U_cu0->u_in(u_in);
        U_cu0->e_in(e_sig);
        U_cu0->w_out(w0_sig);

        U_cu1 = new CoeffUpdateCell("U_cu1");
        U_cu1->clock(clock);
        U_cu1->reset(reset);
        U_cu1->mu(mu);
        U_cu1->u_in(u1_sig);
        U_cu1->e_in(e_sig);
        U_cu1->w_out(w1_sig);

        U_cu2 = new CoeffUpdateCell("U_cu2");
        U_cu2->clock(clock);
        U_cu2->reset(reset);
        U_cu2->mu(mu);
        U_cu2->u_in(u2_sig);
        U_cu2->e_in(e_sig);
        U_cu2->w_out(w2_sig);

        U_cu3 = new CoeffUpdateCell("U_cu3");
        U_cu3->clock(clock);
        U_cu3->reset(reset);
        U_cu3->mu(mu);
        U_cu3->u_in(u3_sig);
        U_cu3->e_in(e_sig);
        U_cu3->w_out(w3_sig);

        U_cu4 = new CoeffUpdateCell("U_cu4");
        U_cu4->clock(clock);
        U_cu4->reset(reset);
        U_cu4->mu(mu);
        U_cu4->u_in(u4_sig);
        U_cu4->e_in(e_sig);
        U_cu4->w_out(w4_sig);

        U_cu5 = new CoeffUpdateCell("U_cu5");
        U_cu5->clock(clock);
        U_cu5->reset(reset);
        U_cu5->mu(mu);
        U_cu5->u_in(u5_sig);
        U_cu5->e_in(e_sig);
        U_cu5->w_out(w5_sig);

        U_cu6 = new CoeffUpdateCell("U_cu6");
        U_cu6->clock(clock);
        U_cu6->reset(reset);
        U_cu6->mu(mu);
        U_cu6->u_in(u6_sig);
        U_cu6->e_in(e_sig);
        U_cu6->w_out(w6_sig);

        U_cu7 = new CoeffUpdateCell("U_cu7");
        U_cu7->clock(clock);
        U_cu7->reset(reset);
        U_cu7->mu(mu);
        U_cu7->u_in(u7_sig);
        U_cu7->e_in(e_sig);
        U_cu7->w_out(w7_sig);

        U_cu8 = new CoeffUpdateCell("U_cu8");
        U_cu8->clock(clock);
        U_cu8->reset(reset);
        U_cu8->mu(mu);
        U_cu8->u_in(u8_sig);
        U_cu8->e_in(e_sig);
        U_cu8->w_out(w8_sig);

        U_cu9 = new CoeffUpdateCell("U_cu9");
        U_cu9->clock(clock);
        U_cu9->reset(reset);
        U_cu9->mu(mu);
        U_cu9->u_in(u9_sig);
        U_cu9->e_in(e_sig);
        U_cu9->w_out(w9_sig);

        U_cu10 = new CoeffUpdateCell("U_cu10");
        U_cu10->clock(clock);
        U_cu10->reset(reset);
        U_cu10->mu(mu);
        U_cu10->u_in(u10_sig);
        U_cu10->e_in(e_sig);
        U_cu10->w_out(w10_sig);

        U_cu11 = new CoeffUpdateCell("U_cu11");
        U_cu11->clock(clock);
        U_cu11->reset(reset);
        U_cu11->mu(mu);
        U_cu11->u_in(u11_sig);
        U_cu11->e_in(e_sig);
        U_cu11->w_out(w11_sig);

        SC_METHOD(assign_outputs);
        sensitive << d_hat_sig << e_sig
                  << w0_sig << w1_sig << w2_sig << w3_sig << w4_sig << w5_sig
                  << w6_sig << w7_sig << w8_sig << w9_sig << w10_sig << w11_sig;
    }
};

#endif
