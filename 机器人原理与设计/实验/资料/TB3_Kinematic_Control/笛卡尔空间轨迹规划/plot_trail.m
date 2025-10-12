%% 建立三轴机械臂DH参数 此时初始状态为竖直状态
L1=Link('d',111.5,'a',0,'alpha',0,'modified'); 
L2=Link('d',127.1,'a',0,'alpha',pi/2,'offset',-pi/2,'modified');  
L3=Link('d',-103.8,'a',-270,'alpha',0,'offset',pi/2,'modified');
L4=Link('d',262.5,'a',0,'alpha',-pi/2,'offset',0,'modified'); %虚拟关节
robot = SerialLink([L1 L2 L3 L4],'name',' ');         %建立连杆机器人
%%
theta = Q;
%% 绘制动态运行图形
robot.plot(theta,'trail','b');                    %显示关节角度变化

