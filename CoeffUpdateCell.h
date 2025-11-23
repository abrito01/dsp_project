#ifndef COEFF_UPDATE_CELL_H
#define COEFF_UPDATE_CELL_H

#include "systemc.h"
#include "mult.h"
#include "add.h"
#include "dff.h"

SC_MODULE(CoeffUpdateCell)
{
    sc_in<bool>   clock;
    sc_in<bool>   reset;
    sc_in<double> mu;     // step size
    sc_in<double> u_in;   // u_m(n)
    sc_in<double> e_in;   // e(n)
    sc_out<double> w_out; // w_m(n)

    // internal ------------------
    sc_signal<double> me_sig;      // mu * e
    sc_signal<double> delta_sig;   // mu * e * u
    sc_signal<double> w_next_sig;  // w(n) + delta
    sc_signal<double> w_reg_sig;   // registered coefficient

    mult *U_mult_me;
    mult *U_mult_ue;
    add  *U_add;
    dff  *U_dff;

    void copy_output();

    SC_CTOR(CoeffUpdateCell)
    {
        // mu * e
        U_mult_me = new mult("U_mult_me");
        U_mult_me->in1(mu);
        U_mult_me->in2(e_in);
        U_mult_me->out(me_sig);

        // (mu * e) * u
        U_mult_ue = new mult("U_mult_ue");
        U_mult_ue->in1(me_sig);
        U_mult_ue->in2(u_in);
        U_mult_ue->out(delta_sig);

        // w_next = w_curr + delta
        U_add = new add("U_add");
        U_add->in1(w_reg_sig);
        U_add->in2(delta_sig);
        U_add->out(w_next_sig);

        // register for w
        U_dff = new dff("U_dff");
        U_dff->clock(clock);
        U_dff->reset(reset);
        U_dff->in_data(w_next_sig);
        U_dff->out_q(w_reg_sig);

        SC_METHOD(copy_output);
        sensitive << w_reg_sig;
    }
};

#endif
