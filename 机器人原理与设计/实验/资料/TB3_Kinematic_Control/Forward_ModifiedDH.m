function [T40, pos] = Forward_ModifiedDH(theta)
%正向运动学求解程序
%*************************************************************************
%% [THETA D A ALPHA SIGMA OFFSET]此时初始状态为竖直状态
% L1 = Link([0   111.5    0            0        0    0],'modified'); 
% L2 = Link([0       0        0         pi/2      0    -pi/2],'modified');
% L3 = Link([0       0    -270       0        0    0],'modified');
d1=111.5;d2=127.1;d3=-103.8;d4=262.5;
a0=0;a1=0;a2=-270;a3=0;
a1p0=0; a1p1=pi/2;a1p2=0;a1p3=-pi/2;
offset = [0 -90 90 0];
theta=[30 30 30 0];
theta=(theta+offset)*pi/180;
theta1=theta(1);theta2=theta(2);theta3=theta(3);theta4=theta(4);
T10=[               cos(theta1),             -sin(theta1),             0,               a0;
               sin(theta1)*cos(a1p0), cos(theta1)*cos(a1p0),-sin(a1p0),-d1*sin(a1p0);
               sin(theta1)*sin(a1p0),  cos(theta1)*sin(a1p0), cos(a1p0), d1*cos(a1p0);
                            0,                                  0,                    0,               1
         ];
T21=[               cos(theta2),              -sin(theta2),           0,             a1;
              sin(theta2)*cos(a1p1), cos(theta2)*cos(a1p1),-sin(a1p1),-d2*sin(a1p1);
              sin(theta2)*sin(a1p1),  cos(theta2)*sin(a1p1),  cos(a1p1), d2*cos(a1p1);
                            0,                                  0,                  0,               1
        ];
T32=[               cos(theta3),             -sin(theta3),            0,            a2;
             sin(theta3)*cos(a1p2), cos(theta3)*cos(a1p2),-sin(a1p2),-d3*sin(a1p2);
             sin(theta3)*sin(a1p2),  cos(theta3)*sin(a1p2),  cos(a1p2), d3*cos(a1p2);
                            0,                              0,                      0,               1
        ];
T43=[              cos(theta4),             -sin(theta4),            0,              a3;
            sin(theta4)*cos(a1p3), cos(theta4)*cos(a1p3),-sin(a1p3),-d4*sin(a1p3);
            sin(theta4)*sin(a1p3),  cos(theta4)*sin(a1p3),  cos(a1p3), d4*cos(a1p3);
                           0,                               0,                     0,                1
        ];
disp('机器人基座坐标系到末端执行器坐标的变换矩阵T60为:')
T40=T10*T21*T32*T43;
%% 求未端位置
    X=T40(1,4);Y=T40(2,4);Z=T40(3,4);
    pos=T40;
    if abs(abs(pos(1,3))-1) < eps 
    % singularity
        rpy(1) = 0;% roll is zero
        if pos(1,3)>0
            rpy(3) = atan2(pos(3,2),pos(2,2));% R+Y
        else
            rpy(3) = -atan2(pos(2,1),pos(3,1));% R-Y
        end
        rpy(2)= asin(pos(1,3));
    else
        rpy(1) = -atan2 (pos(1,2), pos(1,1));
        rpy(3) = -atan2(pos(2,3), pos(3,3));
        rpy(2) = atan(pos(1,3)*cos(rpy(1))/pos(1,1));
    end
    RPY = rpy*180/pi;
    Rall = RPY(1);
    Pitch = RPY(2);
    Yaw = RPY(3);
    Pos = [X,Y,2,Rall,Pitch, Yaw]
end