clear;clc;

s_addr="/dev/cu.usbmodem1101";
s_ports=serialportlist("available");
if ~ismember(s_addr, s_ports)
    disp("Port not found or busy!");
    return;
end
s=serialport(s_addr, 115200);
configureTerminator(s, "CR/LF");
pause(1);
flush(s);
readline(s);  %garbage line

f=100;
tduration=10;
N=f*tduration;
t=zeros(1,N);
count=zeros(1,N);

figure(1);clf;hold on;grid on;
h = plot(nan, nan,'k','LineWidth',2);
for i=1:N
    line=readline(s);
    % disp(line);
    data=sscanf(line, "%f:%f");
    t(i)=data(1)/1000;
    count(i)=data(2);
    
    h.XData = t(1:i); 
    h.YData = count(1:i);
    drawnow limitrate;
end

save("data_usb_serial.mat", "t", "count");


clear s;