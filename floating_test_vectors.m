% Floating point LMS adaptive equalizer
% - builds floating-point reference
% - writes test vectors for SystemC (d, u, and reference outputs)

clear; close all; clc;

rng(42,'twister'); % Reproducible RNG

%% Parameters
N   = 1012;   % training length (1000 + 12)
M   = 12;     % 12 tap
beta= 3.0;    % raised cosine param
nRC = 1:3;
h   = 0.5*(1 + cos(2*pi*(nRC-2)/beta)).';   % [0.25;1;0.25]
sigma = 0.01;  % noise std
mu  = 0.03;    % LMS step

%% Training, channel, noise
d = 2*(randi([0,1],N,1))-1;   % +/- 1
u = filter(h,1,d) + sigma*randn(N,1);  % ISI + noise

%% Run LMS float
[w,dhat,e,dmiddle] = lms_float(u,d,M,mu);

% d vs u
signal    = u(:); 
reference = d(:);
snr_du_db = 10*log10( mean(reference.^2) / mean((reference - signal).^2) );

% Determine convergence region from error moving average
ma = movmean(abs(e),25);
th = 0.05;  % threshold where eye is open
idx0 = find(ma<th,1,'first'); 
snr_post_db = snr_db(dhat(idx0:end), dmiddle(idx0:end));

%% Plots (Part 1)
if ~exist('figures_floating_point','dir') 
    mkdir figures_floating_point; 
end

% 1) Time plot and eye diagram of d(n)
figure; 
plot(d,'LineWidth',1); 
grid on; 
title('Training sequence d(n)');
xlabel('Sample'); 
ylabel('Amplitude'); 
saveas(gcf,'figures_floating_point/part1_d_time.png');

figure; 
eye_plot(d,2,400,'Eye Diagram: d(n)');
saveas(gcf,'figures_floating_point/part1_d_eye.png');

% 2) Time plot and eye diagram of u(n)
figure; 
plot(u,'LineWidth',1); 
grid on; 
title('Corrupted sequence u(n)');
xlabel('Sample'); 
ylabel('Amplitude'); 
saveas(gcf,'figures_floating_point/part1_u_time.png');

figure; 
eye_plot(u,2,400,'Eye Diagram: u(n)'); 
saveas(gcf,'figures_floating_point/part1_u_eye.png');

% 3) Error time plot & convergence
figure; 
plot(e,'LineWidth',1); 
grid on;
hold on; 
yline(th,'--');
xline(idx0,'--');
title('Error e(n) and convergence mark'); 
xlabel('Sample'); 
ylabel('Error');
legend('e(n)','threshold','start index','Location','best');
saveas(gcf,'figures_floating_point/part1_e_time.png');

% 4) Time plot and eye diagram of d_hat(n)
figure; 
plot(dhat(idx0:end),'LineWidth',1); 
grid on;
title(sprintf('Equalized output dhat(n), starting @ %d',idx0));
xlabel('Sample');
ylabel('Amplitude'); 
saveas(gcf,'figures_floating_point/part1_dhat_time.png');

figure; 
eye_plot(dhat(idx0:end),2,400,'Eye Diagram: dhat(n) (steady-state)');
saveas(gcf,'figures_floating_point/part1_dhat_eye.png');

% 5) Channel and equalizer impulse/frequency responses
figure; 
stem(h,'filled'); 
grid on; 
title('Channel impulse response h(n)');
xlabel('Tap'); 
ylabel('Amplitude'); 
saveas(gcf,'figures_floating_point/part1_h_imp.png');

figure; 
freqz(h,1,1024); 
title('Channel frequency response H(e^{j\omega})');
saveas(gcf,'figures_floating_point/part1_h_freq.png');

figure; 
stem(w,'filled'); 
grid on; 
title('Final equalizer taps w');
xlabel('Tap'); 
ylabel('Amplitude'); 
saveas(gcf,'figures_floating_point/part1_w_imp.png');

figure; 
freqz(w,1,1024); 
title('Equalizer freq. response W(e^{j\omega})');
saveas(gcf,'figures_floating_point/part1_w_freq.png');

%% Report (Part 1)
fprintf('\n========== PART 1 (FLOAT) RESULTS ==========\n');
fprintf('Channel h = [%.2f %.2f %.2f]^T\n', h);
fprintf('Final w (12 taps):\n'); disp(w(:).');

%% ------------------------------------------------------------------------
%% Write test vectors and MATLAB reference outputs for SystemC (Part 3)
%% ------------------------------------------------------------------------

% Input vector filenames 
% SystemC testbench reads these
d_in_file   = 'd_train.txt';   % training sequence d(n)
u_in_file   = 'u_corr.txt';    % corrupted sequence u(n)

% Malab reference outputs
dhat_ref_file = 'dhat_ref.txt';
e_ref_file    = 'e_ref.txt';
w_ref_file    = 'w_ref.txt';

save('ae_reference.mat','d','u','dhat','e','w','mu','h','N','M');

% Training sequence for SystemC
fid = fopen(d_in_file,'w');
fprintf(fid,'%.10f\n', d);
fclose(fid);

% Corrupted sequence for SystemC
fid = fopen(u_in_file,'w');
fprintf(fid,'%.10f\n', u);
fclose(fid);

% Reference outputs
fid = fopen(dhat_ref_file,'w');
fprintf(fid,'%.10f\n', dhat);
fclose(fid);

fid = fopen(e_ref_file,'w');
fprintf(fid,'%.10f\n', e);
fclose(fid);

fid = fopen(w_ref_file,'w');
fprintf(fid,'%.10f\n', w(:));
fclose(fid);

fprintf('\nWrote SystemC input vectors to %s and %s\n', d_in_file, u_in_file);
fprintf('Wrote MATLAB reference outputs to %s, %s, %s\n', ...
    dhat_ref_file, e_ref_file, w_ref_file);
