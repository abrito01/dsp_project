%% ------------------------------------------------------------------------
%% MATLAB vs SystemC floating point comparison (Part 3)
%% ------------------------------------------------------------------------

clear; close all; clc;

sc_dhat_file = 'dhat_sysc.txt';   % SystemC FIR output
sc_e_file    = 'e_sysc.txt';      % SystemC error e(n)
sc_w_file    = 'w_sysc.txt';      % SystemC final coefficients w(1012)

load ae_reference.mat;

if exist(sc_dhat_file,'file') && exist(sc_e_file,'file') && exist(sc_w_file,'file')

    dhat_sc = load(sc_dhat_file);
    e_sc    = load(sc_e_file);
    w_sc    = load(sc_w_file);

    dhat_mat = dhat(2:end);
    dhat_sc  = dhat_sc(1:end-1);

    e_mat = e(2:end);
    e_sc  = e_sc(1:end-1);

    L_dhat = length(dhat_mat);
    L_e_sig = length(e_mat);

    % Final coefficients
    Lw    = min(length(w), length(w_sc));
    w_mat = w(1:Lw);
    w_sc  = w_sc(1:Lw);

    % Sum of squared errors
    sse_dhat = sum( (dhat_mat - dhat_sc).^2 );
    sse_e    = sum( (e_mat    - e_sc   ).^2 );
    sse_w    = sum( (w_mat    - w_sc   ).^2 );

    % Folder for comparison plots
    if ~exist('figures_systemc_compare','dir')
        mkdir figures_systemc_compare;
    end

    % Overlay: dhat
    figure;
    plot(1:L_dhat, dhat_mat, 1:L_dhat, dhat_sc, '--');
    grid on;
    xlabel('Sample');
    ylabel('Amplitude');
    title(sprintf('dhat(n): MATLAB vs SystemC  (SSE = %.3e)', sse_dhat));
    legend('MATLAB','SystemC','Location','best');
    saveas(gcf,'figures_systemc_compare/dhat_matlab_vs_systemc.png');

    % Overlay: e(n)
    figure;
    plot(1:L_e_sig, e_mat, 1:L_e_sig, e_sc, '--');
    grid on;
    xlabel('Sample');
    ylabel('Error');
    title(sprintf('e(n): MATLAB vs SystemC  (SSE = %.3e)', sse_e));
    legend('MATLAB','SystemC','Location','best');
    saveas(gcf,'figures_systemc_compare/e_matlab_vs_systemc.png');

    % Overlay: final coefficients w(1012)
    taps = 0:(Lw-1);
    figure;
    stem(taps, w_mat,'filled'); hold on;
    stem(taps, w_sc,'r');
    grid on;
    xlabel('Tap index');
    ylabel('Coefficient value');
    title(sprintf('w(1012): MATLAB vs SystemC  (SSE = %.3e)', sse_w));
    legend('MATLAB','SystemC','Location','best');
    saveas(gcf,'figures_systemc_compare/w_matlab_vs_systemc.png');

    fprintf('\n========== SYSTEMC FLOATING-POINT COMPARISON ==========\n');
    fprintf('SSE(dhat) = %.6e\n', sse_dhat);
    fprintf('SSE(e)    = %.6e\n', sse_e);
    fprintf('SSE(w)    = %.6e\n', sse_w);

else
    fprintf('\nSystemC output files not found.\n');
    fprintf('Expecting: %s, %s, %s\n', sc_dhat_file, sc_e_file, sc_w_file);
    fprintf('Run the SystemC executable so it writes those files, then rerun this script for the comparison.\n');
end
