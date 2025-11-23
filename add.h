#ifndef ADD_H
#define ADD_H

#include "systemc.h"

SC_MODULE(add)
{
    sc_out<double> out;
    sc_in<double>  in1;
    sc_in<double>  in2;

    void do_add();

    SC_CTOR(add)
    {
        SC_METHOD(do_add);
        sensitive << in1 << in2;
    }
};

#endif
