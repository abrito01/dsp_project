#ifndef DFF_H
#define DFF_H

#include "systemc.h"

SC_MODULE(dff)
{
    sc_out<double> out_q;
    sc_in<double>  in_data;
    sc_in<bool>    clock;
    sc_in<bool>    reset;

    void do_dff_pos();

    SC_CTOR(dff)
    {
        SC_METHOD(do_dff_pos);
        sensitive << clock.pos();
        sensitive << reset;
    }
};

#endif
