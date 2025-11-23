#include "systemc.h"
#include <iostream>
#include <fstream>

#include "adaptive_eq_top.h"

int sc_main(int argc, char* argv[])
{
    sc_clock clock("clock", 10, SC_NS);
    sc_signal<bool>   reset;
    sc_signal<double> d_in;
    sc_signal<double> u_in;
    sc_signal<double> mu;

    sc_signal<double> d_hat_out;
    sc_signal<double> e_out;

    sc_signal<double> w0_out;
    sc_signal<double> w1_out;
    sc_signal<double> w2_out;
    sc_signal<double> w3_out;
    sc_signal<double> w4_out;
    sc_signal<double> w5_out;
    sc_signal<double> w6_out;
    sc_signal<double> w7_out;
    sc_signal<double> w8_out;
    sc_signal<double> w9_out;
    sc_signal<double> w10_out;
    sc_signal<double> w11_out;

    AdaptiveEQ ae("ae");
    ae.clock(clock);
    ae.reset(reset);
    ae.d_in(d_in);
    ae.u_in(u_in);
    ae.mu(mu);

    ae.d_hat_out(d_hat_out);
    ae.e_out(e_out);

    ae.w0_out(w0_out);
    ae.w1_out(w1_out);
    ae.w2_out(w2_out);
    ae.w3_out(w3_out);
    ae.w4_out(w4_out);
    ae.w5_out(w5_out);
    ae.w6_out(w6_out);
    ae.w7_out(w7_out);
    ae.w8_out(w8_out);
    ae.w9_out(w9_out);
    ae.w10_out(w10_out);
    ae.w11_out(w11_out);

    std::ifstream d_file("d_train.txt");
    std::ifstream u_file("u_corr.txt");

    if (!d_file.is_open() || !u_file.is_open())
    {
        std::cerr << "Error opening input files d_train.txt or u_corr.txt, RUN MATLAB FIRST" << std::endl;
        return 1;
    }

    std::ofstream y_file("dhat_sysc.txt");
    std::ofstream e_file("e_sysc.txt");
    std::ofstream w_file("w_sysc.txt");

    if (!y_file.is_open() || !e_file.is_open() || !w_file.is_open())
    {
        std::cerr << "Error opening output files" << std::endl;
        return 1;
    }

    // step size
    mu.write(0.03);

    // reset
    reset.write(true);
    d_in.write(0.0);
    u_in.write(0.0);
    sc_start(50, SC_NS); // few cycles in reset

    reset.write(false);

    double d_sample = 0.0;
    double u_sample = 0.0;
    int    sample_count = 0;

    while (d_file >> d_sample && u_file >> u_sample)
    {
        d_in.write(d_sample);
        u_in.write(u_sample);

        
        sc_start(10, SC_NS);

        // log outputs
        y_file << d_hat_out.read() << std::endl;
        e_file << e_out.read() << std::endl;

        sample_count++;
    }

    // after all samples, write final coefficients
    w_file << w0_out.read()  << std::endl;
    w_file << w1_out.read()  << std::endl;
    w_file << w2_out.read()  << std::endl;
    w_file << w3_out.read()  << std::endl;
    w_file << w4_out.read()  << std::endl;
    w_file << w5_out.read()  << std::endl;
    w_file << w6_out.read()  << std::endl;
    w_file << w7_out.read()  << std::endl;
    w_file << w8_out.read()  << std::endl;
    w_file << w9_out.read()  << std::endl;
    w_file << w10_out.read() << std::endl;
    w_file << w11_out.read() << std::endl;

    d_file.close();
    u_file.close();
    y_file.close();
    e_file.close();
    w_file.close();

    std::cout << "Simulation finished. Processed " << sample_count << " samples." << std::endl;

    return 0;
}
