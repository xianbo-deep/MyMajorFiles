
clear;clc,close all;
%% 建立机器人标准DH参数，初始状态为竖直状态
% L1=Link('d',0,'a',200,'alpha',pi/2,'offset',0,'standard');%%该200表示第一个旋转关节到第二个旋转关节之间的距离
% L2=Link('d',0,'a',0,'alpha',pi/2,'offset',pi/2,'standard');
% L3=Link('theta',0,'a',0,'alpha',0,'offset',300,'standard');%%该300表示第二个旋转关节到第三个移动关节起点之间的距离
% L1.qlim=[-pi/2,pi/2];
% L2.qlim =[-pi/6,pi/4];
% L3.qlim=[0,650];
% robot = SerialLink([L1 L2 L3],'name','       '); %建立连杆机器人   
L1=Link('d',111.5,'a',0,'alpha',0,'modified'); 
L2=Link('d',127.1,'a',0,'alpha',pi/2,'offset',-pi/2,'modified');  
L3=Link('d',-103.8,'a',-270,'alpha',0,'offset',pi/2,'modified');
L4=Link('d',262.5,'a',0,'alpha',-pi/2,'offset',0,'modified'); %虚拟关节
robot = SerialLink([L1 L2 L3 L4],'name ','3axis');         %建立连杆机器人
%% 给定三个末端的空间位置 ，三组参考值
% StepSize_Simulation=200;StepSize_RealControl=2000; %仿真插补次数,实际控制的插补次数不能超过2481
% Step=[StepSize_Simulation,StepSize_RealControl];TimeSize=10;Num=1;           %通过Num确定仿真还是实际插补次数
 %p1=[-200,-200,-200];p2=[-200,0,0];p3=[-200,200,200];
p1=[100,150,200];
p2=[150,200,250];
p3=[200,250,300];
%p2=[160.498,210.498,260.498];
%p3=[234.75,284.75,334.75];
Step=10000;   %空间直线,Step不得少于5000，否则机械臂运动速度较快
%% 进行直线插补、圆弧插补、抛物线插补判断
pos = Interpolation(p1, p2, p3,Step);    %pos为3x(step+1)的矩阵
T=pos';                                       %求转置，T为(step+1)x3的矩阵
JTA=transl(T);                              %将空间位置转化为位置矩阵
Q=zeros(Step+1,4);                     %用于保存逆解求的值,Q为(step+1)x4的矩阵
%% 求逆解
theta_init = [0 0 0 0];
for i=1:Step+1
       %Q(i,:)=ThreeArmIkineMDH([T(i,:),-150,46,0]);
       Q(i,:)=ThreeArmIkineMDH(T(i,1),T(i,2),T(i,3));   %T为轨迹规划点的坐标，通过逆解函数求解关节值记录在矩阵Q中
       theta_init = Q(i,:);                              
end

plot3(T(1:end,1),T(1:end,2),T(1:end,3),'r');
hold on;grid on;
plot3(p1(1),p1(2),p1(3),'o','color','m');
plot3(p2(1),p2(2),p2(3),'o','color','c');
plot3(p3(1),p3(2),p3(3),'o','color','b');
%% 进行动态显示查看关节之间是否发生干涉、碰撞等情况，输入关节角度必须是弧度
% robot.plot(Q);
% robot.plot(Q(i, :) * pi / 180);
% for i = 1:Step+1
%     
%    robot.plot(Q(i,:)) 
%    drawnow;            %更新图形
% end   
    
%% 需要填充PT_t(度)数据矩阵，PT_c(插补次数+1)
%% 控制器在PT模式下的数据，一个数据执行时间为2ms，建议数据量为至少2000
PT_t = zeros(4,Step+1);           %三个关节的角度
PT_c = Step+1;                    % 轨迹数量
QS_T = Q'*180/pi;                 %求转置，QS_T为4x(step+1)的矩阵
Gain=1;                           %发送给驱动器的放大系数提高数据精度，不可更改默认为1
for i = 1:PT_c
    PT_t(1,i) = QS_T(1,i)*Gain;   
    PT_t(2,i) = QS_T(2,i)*Gain;
    PT_t(3,i) = -QS_T(3,i)*Gain;     
    PT_t(4,i) = QS_T(4,i)*Gain;   
end
%% 先验证是否超出限制范围，在动态仿真看关节之间是否发生干涉、碰撞等情况
% 查看关节角度是否发生突变并且不要超出限制范围，如果发生突变表示，生成的轨迹点是有问题的，重新生成新的轨迹
figure
subplot(4,2,1), plot(PT_t(1,1:Step+1)/Gain,'.'),xlabel('t'),ylabel('theta1');grid on; % PT模式下，theta1为-179~+179
subplot(4,2,2), plot(PT_t(2,1:Step+1)/Gain,'.'),xlabel('t'),ylabel('theta2');grid on; % PT模式下，theta2为-146~+146
subplot(4,2,3), plot(-PT_t(3,1:Step+1)/Gain,'.'),xlabel('t'),ylabel('theta3');grid on; % PT模式下，theta3为-149~+149
%% 清楚多余数据，保留关键数据
% save('PTdata.mat','PT_t','PT_c','TimeSize','Q');clear,clc;
% load('PTdata.mat');



