#include "sub.h"

void sub::do_sub()
{
    // e(n) = d_mid - d_hat
    out.write(in1.read() - in2.read());
}
