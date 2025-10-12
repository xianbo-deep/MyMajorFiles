package Homework.test3.task2;

import java.util.*;
public class VIP_gradeMath extends gradeMath {
    public VIP_gradeMath(String clanum, int snum) {
        super(clanum, snum);
        sno = new String[snum];
    }
    int maxk; // 最高分学生序号
    int mink; // 最低分学生序号
    String []sno;
    void inputs(){
        System.out.println("请输入学生学号，一共有"+snum+"位学生");
        for(int i = 0; i < snum;i++) {
            System.out.println("请输入第"+(i+1)+"位学生的学号");
            Scanner s = new Scanner(System.in);
                String input = s.nextLine();
            boolean isDuplicate = false;
            for(int j = 0; j < i; j++) {
                if(input.equals(sno[j])) {
                    isDuplicate = true;
                    break;
                }
            }
            while(isDuplicate){
                System.out.println("学号已存在，请重新输入");
                input = s.nextLine();
                // 再次检查新输入的是否重复
                isDuplicate = false;
                for(int j = 0; j < i; j++) {
                    if(input.equals(sno[j])) {
                        isDuplicate = true;
                        break;
                    }
                }
            }
            sno[i] = input;
        }
    }
    void maxgrade() {
       maxg = grade[0];
        maxk = 0;
        for(int i = 1;i < grade.length;i++) {
            if(grade[i] > maxg) {
               maxg = grade[i];
                maxk = i;
            }
        }
    }
    void mingrade() {
        ming = grade[0];
        mink = 0;
        for(int i = 1;i < grade.length;i++) {
            if(grade[i] < ming) {
                ming = grade[i];
                mink = i;
            }
        }
    }
    void search() {
        System.out.println("班级：" + cnum + " 共有 " + snum + " 名学生");
        System.out.println("最高分：学号 " + sno[maxk] + " 的学生，成绩为 " + maxg + " 分");
        System.out.println("最低分：学号 " + sno[mink] + " 的学生，成绩为 " + ming + " 分");
        System.out.println("平均分：" + avggra + " 分");
        System.out.println("学生学号为：");
        for(int i = 0;i < snum;i++){
            System.out.print(sno[i]+" ");
        }
        System.out.println();
    }

    void exchangestu(VIP_gradeMath otherClass){
        Scanner sc = new Scanner(System.in);
        System.out.println("请输入本班级("+cnum+")中要交换的学生的学号");
        String str1 = sc.nextLine();
        int index1 = -1;
        for(int i = 0;i < sno.length;i++){
            if(sno[i].equals(str1)) {
                index1 = i;
                break;
            }
        }
        if(index1 == -1) {
            System.out.println("该学号不存在于"+cnum);
            return;
        }
        System.out.println("请输入本班级("+otherClass.cnum+")中要交换的学生的学号");
        String str2 = sc.nextLine();
        int index2 = -1;
        for(int i = 0;i < otherClass.sno.length;i++){
            if(otherClass.sno[i].equals(str2)) {
                index2 = i;
                break;
            }
        }
        if(index2 == -1) {
            System.out.println("该学号不存在于"+otherClass.cnum);
            return;
        }
        String temp = sno[index1];
        sno[index1] = otherClass.sno[index2];
        otherClass.sno[index2] = temp;
        System.out.println("转班成功");
        search();
        otherClass.search();
    }
    void run() {
        inputs();
        inputg();
        maxgrade();
        mingrade();
        avggrade();
        search();
    }
}
