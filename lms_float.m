function [w,dhat,e,dmiddle] = lms_float(u,d,M,mu)
% LMS with middle of d_vec (6th sample)
N = numel(d);
uvec = zeros(M,1);
dvec = zeros(M,1);
w    = zeros(M,1);
dhat = zeros(N,1);
e    = zeros(N,1);
dmiddle = zeros(N,1);

for n = 1:N
    % shift in new samples
    dvec = [d(n); dvec(1:end-1)];
    uvec = [u(n); uvec(1:end-1)];
    % filter output and error using middle (6th) sample of d_vec
    dhat(n)   = w.'*uvec;
    dmiddle(n)= dvec(6);
    e(n)      = dmiddle(n) - dhat(n);
    % LMS update
    w = w + mu*(uvec*e(n));
end
end
