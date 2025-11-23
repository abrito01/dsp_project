#include "dff.h"

void dff::do_dff_pos()
{
    if (reset.read())
    {
        out_q.write(0.0);
    }
    else
    {
        // triggered on rising edge of clock
        out_q.write(in_data.read());
    }
}
