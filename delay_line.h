#ifndef DELAY_LINE_H
#define DELAY_LINE_H

#include "systemc.h"
#include "dff.h"

SC_MODULE(DelayLine)
{
    sc_in<bool>   clock;
    sc_in<bool>   reset;
    sc_in<double> d_in;    // training sequence d(n)
    sc_out<double> d_mid;  // delayed middle sample

    sc_signal<double> d0_sig, d1_sig, d2_sig, d3_sig;

    dff *U_dff0;
    dff *U_dff1;
    dff *U_dff2;
    dff *U_dff3;
    dff *U_dff4;

    SC_CTOR(DelayLine)
    {
        U_dff0 = new dff("U_dff0");
        U_dff0->clock(clock);
        U_dff0->reset(reset);
        U_dff0->in_data(d_in);
        U_dff0->out_q(d0_sig);

        U_dff1 = new dff("U_dff1");
        U_dff1->clock(clock);
        U_dff1->reset(reset);
        U_dff1->in_data(d0_sig);
        U_dff1->out_q(d1_sig);

        U_dff2 = new dff("U_dff2");
        U_dff2->clock(clock);
        U_dff2->reset(reset);
        U_dff2->in_data(d1_sig);
        U_dff2->out_q(d2_sig);

        U_dff3 = new dff("U_dff3");
        U_dff3->clock(clock);
        U_dff3->reset(reset);
        U_dff3->in_data(d2_sig);
        U_dff3->out_q(d3_sig);

        U_dff4 = new dff("U_dff4");
        U_dff4->clock(clock);
        U_dff4->reset(reset);
        U_dff4->in_data(d3_sig);
        U_dff4->out_q(d_mid);
    }
};

#endif
