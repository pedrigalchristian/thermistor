%% plant.m

close all; clear; clc;

% Variables
tau = 190; % s
C = 1; % Steady State Gain
T_0 = 23;
T_f = 32;
t_f = 800; % Final time
t_0 = 0;
dt = 0.01; % delta time
num_runs = 10; % Number of data collections
outTime = cell(num_runs, 1);
outTemp = cell(num_runs, 1);
Ki_t = cell(num_runs, 1);
Kp_t = cell(num_runs, 1);
Kd_t = cell(num_runs, 1);
FF = 0;

%% Step Input To High
i = 1; % Run 1


% Step Response Parameters
initialStep = 0; %#ok<NASGU>
finalStep = T_f - T_0; %#ok<NASGU>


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
finalStep = T_f - T_0; %#ok<NASGU>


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

%%% Closed Loop Control

%% Proportional Control

figure(3); clf;
set(gcf, "Position", [10, 10, 800, 800])
Kp_runs = [25, 10, 50];
i_t = [3, 4, 5];
t_f = 200;
setpoint = 30;


for j = 1:length(Kp_runs)
    
        % Step Response Parameters
        initialStep = 0; %#ok<NASGU>
        finalStep = (setpoint - T_0); %#ok<NASGU>
        
        Kp = Kp_runs(j);
        Kd = 0;
        Ki = 0;
    
        % open("closed_loop_control.slx");
        sim("closed_loop_control.slx");
        
        
        outTime{i_t(j)} = t1;
        outTemp{i_t(j)} = Temp;
        Ki_t{i_t(j)} = outKi;
        Kp_t{i_t(j)} = outKp;
        Kd_t{i_t(j)} = outKd;
        
        subplot(length(Kp_runs), 1, j);
    
        yyaxis left;
        plot(outTime{i_t(j)}, outTemp{i_t(j)} + T_0, "-b", ...
        "LineWidth", 2, ...
        "DisplayName", "Temperature");
        
        hold on

        plot(outTime{i_t(j)}, setpoint * ones(length(outTime{i_t(j)}), 1), ...
            "k--", ...
            "LineWidth", 2, ...
            "DisplayName", "Setpoint = " + num2str(setpoint) + "C")
        
        
        ylabel("Temperature (T), [C]");
        
        
        yyaxis right;
        plot(outTime{i_t(j)}, Kp_t{i_t(j)}, "-r", ...
            "LineWidth", 2, ...
            "DisplayName", "Kp = " + num2str(Kp));
        ylabel("Kp (F)")
        
        title("Proportional Control");
        xlabel("Time (t), [s]"); 
        grid on; ylim padded;
        legend("show", "Interpreter", "latex");
        hold off;
    
    
end

saveas(gcf,'Proportional-Control.png')

%% Proportional Derivative Controller
t_f = 20;
Kp = 1;
Ki = 0;
Kd = 0;

figure(4); clf;
clear i_t
clear Kd_runs

i_t = [6, 7];
Kd_runs = [0, 5];

for i = 1:length(i_t)

    subplot(length(Kd_runs), 1, i);

    % Step Response Parameters
    setpoint = 30;
    initialStep = 0; %#ok<NASGU>
    finalStep = (setpoint - T_0); %#ok<NASGU>
    Kd = Kd_runs(i);

    
    % open("closed_loop_control.slx");
    sim("closed_loop_control.slx");
    
    
    outTime{i} = t2;
    outTemp{i} = Temp2;
    Ki_t{i} = outKi2;
    Kp_t{i} = outKp2;
    Kd_t{i} = outKd2;
    
    yyaxis left;
    plot(outTime{i}, outTemp{i} + T_0, "-b", ...
    "LineWidth", 2, ...
    "DisplayName", "Temperature");
    
    hold on;
    
    plot(outTime{i}, setpoint * ones(length(outTime{i}), 1), ...
                "k--", ...
                "LineWidth", 2, ...
                "DisplayName", "Setpoint = " + num2str(setpoint) + "C")
            
    
    
    
    ylabel("Temperature (T), [C]");
    
    
    yyaxis right;
    plot(outTime{i}, Kp_t{i}, "-r", ...
        "LineWidth", 2, ...
        "DisplayName", "Kp = " + num2str(Kp));
    
    hold on;
    
    plot(outTime{i}, Kd_t{i}, "-g", ...
        "LineWidth", 2, ...
        "DisplayName", "Kd = " + num2str(Kd));
    
    
    ylabel("Gains (F)")
    
    title("Proportional Derivative Control");
    xlabel("Time (t), [s]"); 
    grid on; ylim padded;
    legend("show", "Interpreter", "latex");
    hold off;

end
saveas(gcf,'Proportional-Derivative-Control.png')


%% PID Controller

%% Proportional Integral Derivative Controller
t_f = 800;
Kp = 25;
Ki = 0.15;
Kd = 50;

setpoint = 30;

figure(5); clf;

i = 8;

% Step Response Parameters
initialStep = 0; %#ok<NASGU>
finalStep = (setpoint - T_0); %#ok<NASGU>

% open("closed_loop_control.slx");
sim("closed_loop_control.slx");


outTime{i} = t1;
outTemp{i} = Temp;
Ki_t{i} = outKi;
Kp_t{i} = outKp;
Kd_t{i} = outKd;

yyaxis left;
plot(outTime{i}, outTemp{i} + T_0, "-b", ...
"LineWidth", 2, ...
"DisplayName", "Temperature");

hold on;

plot(outTime{i}, setpoint * ones(length(outTime{i}), 1), ...
            "k--", ...
            "LineWidth", 2, ...
            "DisplayName", "Setpoint = " + num2str(setpoint) + "C")
        

ylabel("Temperature (T), [C]");


yyaxis right;
plot(outTime{i}, Kp_t{i}, "-r", ...
    "LineWidth", 2, ...
    "DisplayName", "Kp = " + num2str(Kp));

hold on;

plot(outTime{i}, Kd_t{i}, "-g", ...
    "LineWidth", 2, ...
    "DisplayName", "Kd = " + num2str(Kd));

plot(outTime{i}, Ki_t{i}, "-m", ...
    "LineWidth", 2, ...
    "DisplayName", "Ki = " + num2str(Ki));


ylabel("Gains (F)")

title("PID Control");
xlabel("Time (t), [s]");    
grid on;
legend("show", "Interpreter", "latex");
hold off;

saveas(gcf,'PID-Control.png')



%% Functions

% function [] = plotTemperatureResponse(trial_num, fig_num, model_string, ...
%                                       title_string)
%     i = trial_num;
% 
%     open(model_string);
%     sim(model_string);
% 
%     figure(fig_num); clf;
% 
%     outTime{i} = t1;
%     outTemp{i} = Temp;
% 
% 
%     plot(outTime{i}, outTemp{i} + T_0, "-r", ...
%     "LineWidth", 2, ...
%     "DisplayName", "Plant Only");
% 
%     title(title_string);
%     xlabel("Time (t), [s]"); ylabel("Temperature (T), [C]");
%     grid on;
%     legend("show", "Interpreter", "latex");
% 
% end





