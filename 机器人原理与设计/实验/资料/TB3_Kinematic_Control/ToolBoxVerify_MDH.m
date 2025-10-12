clear,clc,close;
%% 建立三轴机械臂DH参数 此时初始状态为竖直状态
L1=Link('d',111.5,'a',0,'alpha',0,'modified'); 
L2=Link('d',127.1,'a',0,'alpha',pi/2,'offset',-pi/2,'modified');  
L3=Link('d',-103.8,'a',-270,'alpha',0,'offset',pi/2,'modified');
% L1=Link('d',121.5,'a',0,'alpha',0,'modified'); 
% L2=Link('d',0,'a',0,'alpha',pi/2,'offset',-pi/2,'modified');  
% L3=Link('d',0,'a',-300,'alpha',0,'offset',0,'modified');
L4=Link('d',262.5,'a',0,'alpha',-pi/2,'offset',0,'modified'); %虚拟关节
robot = SerialLink([L1 L2 L3 L4],'name',' ');         %建立连杆机器人
%%
% theta=[30 15 45 0];  %给定3个关节角度值
 %theta=[60 60 60 0]; 
 %theta=[0  0  0  0]; 
%% 求逆解
itheta =ThreeArmIkineMDH(100,250,200);  
% itheta =ThreeArmIkineMDH(300,150,450)  
theta=itheta(1,:); %逆解结果采用第一组解
 forwarda=robot.fkine(theta/180*pi)   ;       %工具箱求正解的齐次变换矩阵
% [T04,Pos]=Forward_ModifiedDH(theta)     % 自编正解代码，求X,Y,Z,Rall,Pitch,Yaw
 q1=robot.ikine(forwarda,'mask',[1 1 1 0 0 0]) /pi*180;  %工具箱求逆解
% mask vector (6x1) that correspond to translation in X, Y and Z, 
% and rotation about X, Y and Z respectively.
rpy=tr2rpy(forwarda, 'xyz')*180/pi;          %求末端位姿
robot.teach(theta*pi/180 );                    %显示角度调节GUI界面
