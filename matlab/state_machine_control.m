%% state_machine_control.m
% STATE_MACHINE_CONTROL  Simulate bang-bang heater control with LED states.
%
%   Runs state_machine_control_simulink.slx, where the heater switches on
%   and off around three thresholds above ambient (T1 too cold, T2 desired,
%   T3 too hot) and green/yellow/red LEDs report the band. Plots the LED and
%   heater states and the temperature, and saves
%   State-Machine-Control-Plot.jpg.

close all; clear; clc;

t_0 = 0;
t_f = 2000;
dt = 1;

clock_period = 190; % sec
T_amb = 23; % deg C

T1 = 3; % deg C above ambient Temp - "Too Cold"
T2 = 6; % deg C above ambient Temp - "Above Desired Threshold"
T3 = 7; % deg C above ambient Temp - "Too Hot"


open("state_machine_control_simulink.slx");
sim("state_machine_control_simulink.slx");

figure(1); set(gcf, "Position", [10, 10, 800, 600]); 

% Plot Boolean States
subplot(2, 1, 1);
plot(t, green, "b-", ...
     t, yellow, "m--", ...
     t, red, "r--", ...
     t, heater, "k:", ...
     "LineWidth", 1.5);

legend({"Green", "Yellow", "Red", "Heater"})
grid on; ylim padded;
xlabel("Time (t), [s]"); ylabel("Boolean States")
title("Boolean States for LED")


% Plot Temperature Over Time
subplot(2, 1, 2);
plot(t, T1*ones(length(t), 1) + T_amb, "--", ...
    t, T2*ones(length(t), 1) + T_amb, "--", ...
    t, T3*ones(length(t), 1) + T_amb, "--", ...
    t, temp + T_amb, ...
    "Linewidth", 2);

legend({"T1", "T2", "T3", "Temp"})
grid on; ylim padded;
xlabel("Time (t), [s]"); ylabel("Temperature (T), [deg C]")
title("Temperature of Plant over Time")

saveas(gcf, "State-Machine-Control-Plot.jpg");
