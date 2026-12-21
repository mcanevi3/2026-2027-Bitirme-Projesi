% Load and plot an encoder recording made by robot_remote.py (ver4/logs/*.csv)
clear; clc;

fname = "";   % "" = newest file in logs/, or a file name such as "encoders_20261221_153000.csv"

% ---- find the file ----
logdir = fullfile(fileparts(mfilename("fullpath")), "logs");
if fname == ""
    files = dir(fullfile(logdir, "encoders_*.csv"));
    if isempty(files)
        error("No recordings found in %s", logdir);
    end
    [~, newest] = max([files.datenum]);
    fname = files(newest).name;
end
T = readtable(fullfile(logdir, fname));

% ---- quick check of the recording ----
lost = sum(diff(T.seq) - 1);                       % gaps in the packet number = lost packets
fprintf("%s\n%d samples, %.2f s, %d lost packets\n", fname, height(T), T.t_s(end), lost);

% ---- speed in counts per second (smoothed over 25 samples, about 0.25 s) ----
t_mid  = (T.t_s(1:end-1) + T.t_s(2:end)) / 2;
rate_l = movmean(diff(T.count_l) ./ diff(T.t_s), 25);
rate_r = movmean(diff(T.count_r) ./ diff(T.t_s), 25);

% ---- plots ----
figure(1); clf;
tl = tiledlayout(3, 1, "TileSpacing", "compact");
title(tl, strrep(fname, "_", "\_"));

nexttile; hold on; grid on;
plot(T.t_s, T.count_l, "b", "LineWidth", 1.5);
plot(T.t_s, T.count_r, "r", "LineWidth", 1.5);
ylabel("counts"); legend("left", "right", "Location", "northwest");

nexttile; hold on; grid on;
plot(t_mid, rate_l, "b", "LineWidth", 1.5);
plot(t_mid, rate_r, "r", "LineWidth", 1.5);
ylabel("counts / s");

nexttile; hold on; grid on;
plot(T.t_s, T.pwm_l, "b", "LineWidth", 1.5);
plot(T.t_s, T.pwm_r, "r", "LineWidth", 1.5);
ylabel("pwm duty"); xlabel("t [s]");
