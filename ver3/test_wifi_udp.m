clear;clc;

PORT         = 5005;   % UDP port the ESP32 sends to
IDLE_TIMEOUT = 4;      % s without data -> the recording ends (must be longer than the ESP32's blocking move)
MAX_SESSIONS = 3;      % how many recordings before the script quits
N_MAX        = 60000;  % max samples per recording (10 min at 100 Hz)

s=udpport("byte", "LocalPort", PORT);
configureTerminator(s, "CR/LF");

figure(1);clf;hold on;grid on;
hl = plot(nan, nan,'b','LineWidth',2);
hr = plot(nan, nan,'r','LineWidth',2);
xlabel('t [s]'); ylabel('pulse count'); legend('left','right','Location','northwest');

session=0;
while session < MAX_SESSIONS

    % ---- wait until the first packet arrives ----
    fprintf("Waiting for data on UDP port %d ...\n", PORT);
    flush(s);
    while s.NumBytesAvailable == 0
        pause(0.05);
    end

    % ---- record until the data stops ----
    session=session+1;
    fprintf("Recording %d started\n", session);
    t=nan(1,N_MAX);
    count_l=nan(1,N_MAX);
    count_r=nan(1,N_MAX);
    n=0;                                   % number of good packets
    last_rx=tic;                           % time of the last good packet

    while toc(last_rx) < IDLE_TIMEOUT && n < N_MAX
        if s.NumBytesAvailable > 0
            txt=readline(s);
            data=sscanf(txt, "%f:%f:%f");  % format: millis:count_l:count_r
            if numel(data)==3              % damaged packets are skipped
                n=n+1;
                t(n)=data(1)/1000;
                count_l(n)=data(2);
                count_r(n)=data(3);
                last_rx=tic;
                if mod(n,5)==0             % redraw every 5th packet
                    hl.XData=t(1:n);  hl.YData=count_l(1:n);
                    hr.XData=t(1:n);  hr.YData=count_r(1:n);
                    drawnow limitrate;
                end
            end
        else
            pause(0.002);                  % nothing to read, do not spin the CPU
        end
    end

    % ---- save this recording ----
    t=t(1:n)-t(1);                         % time starts at 0
    count_l=count_l(1:n);
    count_r=count_r(1:n);
    hl.XData=t;  hl.YData=count_l;
    hr.XData=t;  hr.YData=count_r;
    drawnow;

    fname=sprintf("data_wifi_udp_%s.mat", string(datetime("now","Format","yyyyMMdd_HHmmss")));
    save(fname, "t", "count_l", "count_r");
    fprintf("Recording %d saved: %d samples -> %s\n", session, n, fname);
end

clear s;
