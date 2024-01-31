%% plant.m

close all; clear; clc;

global outTime;
global outTemp;
global T_0

% Variables
tau = 190; % s
C = 9; % Steady State Gain
T_0 = 23;

t_f = 800; % Final time
t_0 = 0;
dt = 0.01; % delta time
num_runs = 10; % Number of data collections
outTime = cell(num_runs, 1);
outTemp = cell(num_runs, 1);


%% Step Input To High
i = 1; % Run 1

% Step Response Parameters
initialStep = 0; %#ok<NASGU>
finalStep = 1; %#ok<NASGU>


% Simulation
open("plant_model.slx");
sim("plant_model.slx");


% Plot Simulation
outTime{i} = t1;
outTemp{i} = Temp;

figure(1); clf;
plot(outTime{i}, outTemp{i} + T_0, "-r", ...
    "LineWidth", 2, ...
    "DisplayName", "Plant Only");

title("Step Response of Plant");
xlabel("Time (t), [s]"); ylabel("Temperature (T), [C]");
grid on;
legend("show", "Interpreter", "latex");



% Plot temperature at t=tau (time constant)
%%%% Expect 63% of final value

hold on;

maxTemp = max(outTemp{i});
minTemp = min(outTemp{i});

TempAtTau = ( maxTemp - minTemp)  * (1 - exp(-1)) + T_0;
plot(t1, TempAtTau*ones(length(t1), 1), "--b", ...
    "LineWidth", 2, ...
    "DisplayName", " Temp at $\tau$");

%% Step Input To Low
i = 2; % Run 2
figure(2); clf;
% Step Response Parameters
initialStep = 0;
finalStep = 1;


% Simulation
open("plant_model.slx");
sim("plant_model.slx");

outTime{i} = t1;
outTemp{i} = Temp;

% Plot Simulation
plot(outTime{i},  maxTemp - outTemp{i} + T_0, "-r", ...
    "LineWidth", 2, ...
    "DisplayName", "Plant Only");

title("Step Response of Plant");
xlabel("Time (t), [s]"); ylabel("Temperature (T), [C]");
grid on;
legend("show", "Interpreter", "latex");



% Plot temperature at t=tau (time constant)
%%%% Expect 63% of final value

hold on;

TempAtTau = ( max(outTemp{i}) - min(outTemp{i}) ) * (exp(-1)) + T_0;
plot(t1, TempAtTau*ones(length(t1), 1), "--b", ...
    "LineWidth", 2, ...
    "DisplayName", " Temp at $\tau$");

%% Closed Loop Control

%% Proportional Control

% Control Gains
Kp = 25;
Ki = 0;
Kd = 0;


% Step Response Parameters
initialStep = 0; %#ok<NASGU>
finalStep = 1; %#ok<NASGU>


plotTemperatureResponse(3, 3, "closed_loop_control.slx", ...
                        "Proportional Control");




%% Functions

function [] = plotTemperatureResponse(trial_num, fig_num, model_string, ...
                                      title_string)
    i = trial_num;

    global outTime;
    global outTemp;
    global T_0;

    open(model_string);
    sim(model_string);

    figure(fig_num); clf;

    outTime{i} = t1;
    outTemp{i} = Temp;


    plot(outTime{i}, outTemp{i} + T_0, "-r", ...
    "LineWidth", 2, ...
    "DisplayName", "Plant Only");

    title(title_string);
    xlabel("Time (t), [s]"); ylabel("Temperature (T), [C]");
    grid on;
    legend("show", "Interpreter", "latex");

end





