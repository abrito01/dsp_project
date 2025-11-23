#include "add.h"

void add::do_add()
{
    out.write(in1.read() + in2.read());
}
