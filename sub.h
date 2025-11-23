#ifndef SUB_H
#define SUB_H

#include "systemc.h"

SC_MODULE(sub)
{
    sc_out<double> out;   // e(n)
    sc_in<double>  in1;   // delayed d(n)
    sc_in<double>  in2;   // d_hat(n)

    void do_sub();

    SC_CTOR(sub)
    {
        SC_METHOD(do_sub);
        sensitive << in1 << in2;
    }
};

#endif
