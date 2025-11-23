#include "adaptive_eq_top.h"

void AdaptiveEQ::assign_outputs()
{
    d_hat_out.write(d_hat_sig.read());
    e_out.write(e_sig.read());

    w0_out.write(w0_sig.read());
    w1_out.write(w1_sig.read());
    w2_out.write(w2_sig.read());
    w3_out.write(w3_sig.read());
    w4_out.write(w4_sig.read());
    w5_out.write(w5_sig.read());
    w6_out.write(w6_sig.read());
    w7_out.write(w7_sig.read());
    w8_out.write(w8_sig.read());
    w9_out.write(w9_sig.read());
    w10_out.write(w10_sig.read());
    w11_out.write(w11_sig.read());
}
