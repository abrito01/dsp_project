#include "CoeffUpdateCell.h"

void CoeffUpdateCell::copy_output()
{
    w_out.write(w_reg_sig.read());
}
