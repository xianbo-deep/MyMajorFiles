function [theta]=ThreeArmIkineMDH(x, y, z)
%function [theta,state]=ThreeArmIkineMDH(x, y, z)
%#codegen
    %% 机器人工具箱连杆参数
% L1=Link('d',121.5,'a',0,'alpha',0,'modified'); 
% L2=Link('d',122.5,'a',0,'alpha',pi/2,'offset',-pi/2,'modified');
% L3=Link('d',-102,'a',-300,'alpha',0,'offset',pi/2,'modified');
% L4=Link('d',268,'a',0,'alpha',-pi/2,'offset',0,'modified');
    %%        [alpha,a,d,offset] 
    DH_JXB =[ 0     0     111.5    0; 
              90    0     127.1   -90;
              0   -270   -103.8    90;
             -90    0     262.5      0];
    p2=DH_JXB(2,4)/180*pi;p3=DH_JXB(3,4)/180*pi;
    a2=DH_JXB(3,2);
    d1=DH_JXB(1,3);d2=DH_JXB(2,3);d3=DH_JXB(3,3);d4=DH_JXB(4,3);
    A = [x, y, z; 0, 0, 0];
    X=A(1,1);Y=A(1,2);Z=A(1,3);
    theta=zeros(4,4);
    state=0;%state为输出状态,默认为0，
                % 输出为1时表示关节1无解，输出为2时表示关节2无解，输出为3时表示关节3无解
    theta1_1=0;theta1_2=0;
    theta2_1=0;theta2_2=0;theta2_3=0;theta2_4=0;
    theta3_1=0;theta3_2=0;theta3_3=0;theta3_4=0;
    px=X;py=Y;pz=Z;
    %% 求解theta1
    ForJudgment1=px^2+py^2-(d2+d3)^2;       
    if ForJudgment1<-1e-6
            disp('关节1超出工作空间，无法求解');
            theta=zeros(4,4);
            state=1;
    else
        if ForJudgment1>=-1e-6&&ForJudgment1<0
                ForJudgment1=0;
        end
    end
    theta1_1=atan2(py,px)-atan2(-(d2+d3),sqrt(ForJudgment1));
    theta1_2=atan2(py,px)-atan2(-(d2+d3),-sqrt(ForJudgment1));
    theta(1,1)=theta1_1;
    theta(2,1)=theta1_1;
    theta(3,1)=theta1_2;
    theta(4,1)=theta1_2;
    %% 求解theta3
    s3=(-(px^2+py^2+(pz-d1)^2)+((d2+d3)^2+a2^2+d4^2))/(2*a2*d4);  %求解theta3
    if abs(s3)>1
        disp('关节3超出工作空间，无法求解');
        theta=zeros(4,4);
        state=3;
    else
        if (s3>0)&&(s3<1)
            theta3_1=asin(s3);     
            theta3_2=pi-asin(s3); 
    %% 求解theta2
            ForJudgment2=a2^2+d4^2-2*a2*d4*s3-(pz-d1)^2;  %求解theta2
            if ForJudgment2<-1e-6
                disp('超出工作空间，无法求解');
            else
                if ForJudgment2>=-1e-6&&ForJudgment2<0
                    ForJudgment2=0;
                end
            end
            %% 
            a1_1=(pz-d1)*(a2-d4*s3)-sqrt(ForJudgment2)*d4*cos(theta3_1);% 
            b1_1=a2^2+d4^2-2*a2*d4*s3;
            s2_1=a1_1/b1_1;
            if abs(s2_1)>1
                disp('关节2超出工作空间，无法求解');
                theta2_1=0;
                theta2_2=0;
                state=2;
            else
                if (s2_1>0)&&(s2_1<1)
                    theta2_1=asin(s2_1);
                    theta2_2=pi-asin(s2_1);
                elseif (s2_1<0)&&(s2_1>-1)
                    theta2_1=asin(s2_1);
                    theta2_2=-pi-asin(s2_1);
                end
            end
            %% 
            a1_2=(pz-d1)*(a2-d4*s3)-sqrt(ForJudgment2)*d4*cos(theta3_2);% 
            b1_2=a2^2+d4^2-2*a2*d4*s3;
            s2_2=a1_2/b1_2;
            if abs(s2_2)>1
                disp('关节2超出工作空间，无法求解');
                theta2_3=0;
                theta2_4=0;
                state=2;
            else
                 if (s2_2>0)&&(s2_2<1)
                    theta2_3=asin(s2_2);
                    theta2_4=pi-asin(s2_2);
                elseif (s2_2<0)&&(s2_2>-1)
                    theta2_3=asin(s2_2);
                    theta2_4=-pi-asin(s2_2);
                 end
            end
            theta(1,3)=theta3_1;
            theta(2,3)=theta3_2;
            theta(3,3)=theta3_2;
            theta(4,3)=theta3_1;  
            theta(1,2)=theta2_2;
            theta(2,2)=theta2_4;
            theta(3,2)=theta2_1;
            theta(4,2)=theta2_3;
            theta(1:end,2)=theta(1:end,2)-p2;
            theta(1:end,3)=theta(1:end,3)-p3;
            theta=theta*180/pi;
        end
            %%
        if  (s3<0)&&(s3>-1) 
            theta3_1=asin(s3);  
            theta3_2=-pi-asin(s3);  %角度限制
            %%
            ForJudgment3=a2^2+d4^2-2*a2*d4*s3-(pz-d1)^2;  %求解theta2
            if ForJudgment3<-1e-6
                disp('超出工作空间，无法求解');
            else
                if (ForJudgment3>=-1e-6)&&(ForJudgment3<0)
                    ForJudgment3=0;
                end
            end
            %%
            a1_3=(pz-d1)*(a2-d4*s3)-sqrt(ForJudgment3)*d4*cos(theta3_1);% 
            b1_3=a2^2+d4^2-2*a2*d4*s3;
            s2_3=a1_3/b1_3;
            if abs(s2_3)>1
                        disp('关节2超出工作空间，无法求解');
                        theta2_1=0;
                        theta2_2=0;
                        state=2;
            else
                if (s2_3>0)&&(s2_3<1)
                    theta2_1=asin(s2_3);
                    theta2_2=pi-asin(s2_3);
                elseif (s2_3<0)&&(s2_3>-1)
                    theta2_1=asin(s2_3);
                    theta2_2=-pi-asin(s2_3);
                end
            end
            %% 
            a1_4=(pz-d1)*(a2-d4*s3)-sqrt(ForJudgment3)*d4*cos(theta3_2);  
            b1_4=a2^2+d4^2-2*a2*d4*s3;
            s2_4=a1_4/b1_4;
            if abs(s2_4)>1
                        disp('关节2超出工作空间，无法求解');
                        theta2_3=0;
                        theta2_4=0;
                        state=2;
            else
                if (s2_4>0)&&(s2_4<1)
                    theta2_3=asin(s2_4);
                    theta2_4=pi-asin(s2_4);
                elseif (s2_4<0)&&(s2_4>-1)
                    theta2_3=asin(s2_4);
                    theta2_4=-pi-asin(s2_4);
                end
            end
            theta(1,3)=theta3_1;
            theta(2,3)=theta3_2;
            theta(3,3)=theta3_2;
            theta(4,3)=theta3_1;  
            theta(1,2)=theta2_2;
            theta(2,2)=theta2_4;
            theta(3,2)=theta2_1;
            theta(4,2)=theta2_3;
            theta(1:end,2)=theta(1:end,2)-p2;
            theta(1:end,3)=theta(1:end,3)-p3;
            theta=theta*180/pi;
        end
    end
    %% 所有解
    theta_1=[theta1_1,theta2_1-p2,theta3_1-p3,0]*180/pi;  %第一组解，解不对
    theta_2=[theta1_1,theta2_2-p2,theta3_1-p3,0]*180/pi;  %第二组解
    theta_3=[theta1_1,theta2_3-p2,theta3_1-p3,0]*180/pi;  %第三组解，解不对
    theta_4=[theta1_1,theta2_4-p2,theta3_1-p3,0]*180/pi;  %第四组解，解不对
    theta_5=[theta1_1,theta2_1-p2,theta3_2-p3,0]*180/pi;  %第五组解，解不对
    theta_6=[theta1_1,theta2_2-p2,theta3_2-p3,0]*180/pi;  %第六组解，解不对
    theta_7=[theta1_1,theta2_3-p2,theta3_2-p3,0]*180/pi;  %第七组解，解不对
    theta_8=[theta1_1,theta2_4-p2,theta3_2-p3,0]*180/pi;  %第八组解，
    theta_9=[theta1_2,theta2_1-p2,theta3_2-p3,0]*180/pi;  %第九组解
    theta_10=[theta1_2,theta2_2-p2,theta3_1-p3,0]*180/pi;  %第十组解，解不对
    theta_11=[theta1_2,theta2_3-p2,theta3_1-p3,0]*180/pi;  %第十一组解，解不对
    theta_12=[theta1_2,theta2_4-p2,theta3_1-p3,0]*180/pi;  %第十二组解，解不对
    theta_13=[theta1_2,theta2_1-p2,theta3_1-p3,0]*180/pi;  %第十三组解，解不对
    theta_14=[theta1_2,theta2_2-p2,theta3_2-p3,0]*180/pi;  %第十四组解，解不对
    theta_15=[theta1_2,theta2_3-p2,theta3_2-p3,0]*180/pi;  %第十五组解，解不对
    theta_16=[theta1_2,theta2_4-p2,theta3_2-p3,0]*180/pi;  %第十六组解，解不对
     itheta=[theta_1;theta_2;theta_3;theta_4;theta_5;theta_6;theta_7;theta_8;
                 theta_9;theta_10;theta_11;theta_12;theta_13;theta_14;theta_15;theta_16];%所有可能的解
%%    将角度限定在-180—+180
    for i=1:4
        for j=1:4
            if theta(i,j)<=-180
                theta(i,j)=theta(i,j)+360;%将角度限定在-180—+180
            elseif theta(i,j)>180
                theta(i,j)=theta(i,j)-360;%将角度限定在-180—+180
            end
        end
    end
%theta=[itheta(2,:);itheta(8,:);itheta(9,:);itheta(11,:)];%用机器人工具箱验证后，只有四组解符合
theta=itheta(2,:)*pi/180;%用机器人工具箱验证后，选择第一组解最合适
end