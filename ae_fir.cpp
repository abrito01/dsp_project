#include "ae_fir.h"

void AE_FIR::assign_taps()
{
    u1.write(u1_sig.read());
    u2.write(u2_sig.read());
    u3.write(u3_sig.read());
    u4.write(u4_sig.read());
    u5.write(u5_sig.read());
    u6.write(u6_sig.read());
    u7.write(u7_sig.read());
    u8.write(u8_sig.read());
    u9.write(u9_sig.read());
    u10.write(u10_sig.read());
    u11.write(u11_sig.read());

    d_hat.write(sum10_sig.read());
}
