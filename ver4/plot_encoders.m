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

% Motor parameters
CPR=20;
r=0.0325;
wheel_distance=10*0.0325;
% ---- quick check of the recording ----
lost = sum(diff(T.seq) - 1);                       % gaps in the packet number = lost packets
fprintf("%s\n%d samples, %.2f s, %d lost packets\n", fname, height(T), T.t_s(end), lost);

count_left=T.count_l;
count_right=T.count_r;
pwm_left=T.pwm_l;
pwm_right=T.pwm_r;
dir_left  = sign(pwm_left(1:end-1));
dir_right = sign(pwm_right(1:end-1));

theta_left = (count_left - count_left(1)) * 2*pi / CPR;
theta_right = (count_right - count_right(1)) * 2*pi / CPR;
t=T.t_s;
t_mid=0.5*t(1:end-1)+0.5*t(2:end);

figure(1); clf;
subplot(3,1,1);cla;hold on;grid on;
xlabel('t(s)');ylabel("counts"); legend("Location", "northwest");
plot(t, count_left, "b", "LineWidth", 1.5,'DisplayName','left');
plot(t, count_right, "r", "LineWidth", 1.5,'DisplayName','right');

w_left  = diff(theta_left)  ./ diff(t) .* dir_left;
w_right = diff(theta_right) ./ diff(t) .* dir_right;

w_left = movmean(w_left, 25);
w_right = movmean(w_right, 25);
subplot(3,1,2);cla;hold on;grid on;
xlabel('t(s)');ylabel("rad/s"); legend("Location", "northwest");
plot(t_mid, w_left, "b", "LineWidth", 1.5,'DisplayName','left');
plot(t_mid, w_right, "r", "LineWidth", 1.5,'DisplayName','right');

subplot(3,1,3);cla;hold on;grid on;
xlabel('t(s)');ylabel("pwm duty"); legend("Location", "northwest");
plot(t, pwm_left, "b", "LineWidth", 1.5,'DisplayName','left');
plot(t, pwm_right, "r", "LineWidth", 1.5,'DisplayName','right');

v_left=w_left*r;
v_right=w_right*r;

v=0.5*v_left+0.5*v_right;
w_yaw=(v_right-v_left)/wheel_distance;
theta_yaw = cumtrapz(t_mid, w_yaw)*180/pi;

figure(2);clf;
subplot(2,1,1);cla;hold on;grid on;
plot(t_mid,theta_yaw,'k','LineWidth',2);
ylabel("theta yaw");xlabel("t(s)");
subplot(2,1,2);cla;hold on;grid on;
plot(t_mid,v,'k','LineWidth',2);
ylabel("speed (m/s)");xlabel("t(s)");

% y
% |
% |---> x right
vx=v.*cosd(theta_yaw);
vy=v.*sind(theta_yaw);
x = cumtrapz(t_mid, vx);      % m
y = cumtrapz(t_mid, vy);      % m

figure(3); clf;
plot(x, y, 'k', 'LineWidth', 2); hold on; grid on;
plot(x(1), y(1), 'go', 'MarkerFaceColor', 'g');     % start
plot(x(end), y(end), 'rs', 'MarkerFaceColor', 'r'); % end
axis equal; xlabel('x (m)'); ylabel('y (m)');

figure(1);
exportgraphics(gcf,"fig1.png");
figure(2);
exportgraphics(gcf,"fig2.png");
figure(3);
exportgraphics(gcf,"fig3.png");
