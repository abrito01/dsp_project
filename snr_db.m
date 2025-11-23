function val = snr_db(signal, reference)
% SNR = 10*log10( mean(reference.^2) / mean((reference - signal).^2) )
signal    = signal(:); 
reference = reference(:);
val = 10*log10( mean(reference.^2) / mean((reference - signal).^2) );
end
