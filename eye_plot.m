function eye_plot(x, sps, maxTraces, ttl)

    x = x(:);                 % column vector
    spanSym = 2;              % symbols per trace

    N      = numel(x);
    Lseg   = spanSym * sps;   % samples per trace (2 symbols)

    if N < Lseg
        error('Signal too short for eye diagram.');
    end

    % Number of whole symbols in the record
    Nsym = floor(N / sps);

    % Number of 2-symbol segments we can extract (sliding by 1 symbol)
    Kmax = Nsym - spanSym + 1;   % = Nsym - 1
    K    = min(Kmax, maxTraces);

    % Preallocate segment matrix
    segs = zeros(Lseg, K);

    % Starting index of each segment
    for k = 1:K
        idx0       = (k-1)*sps + 1;
        segs(:,k)  = x(idx0 : idx0 + Lseg - 1);
    end

    % Time axis in units of symbol periods: from -1 to (1 - 1/sps)
    t = (-spanSym/2 : 1/sps : spanSym/2 - 1/sps).';

    plot(t, segs, 'LineWidth', 0.5);
    grid on;
    xlim([-0.5, 0.5]);
    xlabel('Time (symbols)');
    ylabel('Amplitude');
    title(ttl);

end
