package Homework.test3.task2;

import java.util.InputMismatchException;

public class gradeDemo {
    public static void main(String []args) {
        gradeMath g[] = new gradeMath[4];
        g[0] = new gradeMath("信息一班", 3);
        g[1] = new gradeMath("信息二班", 2);
        g[2] = new VIP_gradeMath("信息三班", 2);
        g[3] = new VIP_gradeMath("信息四班", 2);
        gradeMath.outclassnum();
        String id;
        while(true){
            System.out.println("请输入班号(输入exchange执行交换)：");
            id = KB.scan();
            if (id.equals("exchange")) {
                exchangeStudents(g);
                System.out.println("是否还有用户，Y:继续，N：退出系统");
                try {
                    String str = KB.scan();
                    if (str.equals("n") || str.equals("N")) {
                        break;
                    } else if (str.equals("y") || str.equals("Y")) {
                        continue;
                    }
                    else {
                        System.out.println("输入格式有误，自动退出");
                        break;
                    }
                }
                catch (InputMismatchException e){
                    System.out.println("输入格式错误，自动退出");
                    break;
                }
            }
            boolean found = false;
            for (int i = 0; i < g.length; i++) {
                if (g[i].cnum.equals(id)) {
                    g[i].run();
                    found = true;
                    break;
                }
            }
            if (!found) {
                System.out.println("未找到该班级!");
            }
            System.out.println("是否还有用户，Y:继续，N：退出系统");
            try {
                String str = KB.scan();
                if (str.equals("n") || str.equals("N")) {
                    break;
                } else if (str.equals("y") || str.equals("Y")) {
                    continue;
                }
                else {
                    System.out.println("输入格式有误，自动退出");
                    break;
                }
            }
            catch (InputMismatchException e){
                System.out.println("输入格式错误，自动退出");
                break;
            }
        }
    }
    private static void exchangeStudents(gradeMath []g){
        System.out.println("请输入第一个VIP班级的班号：");
        String class1 = KB.scan();

        System.out.println("请输入第二个VIP班级的班号：");
        String class2 = KB.scan();
        VIP_gradeMath vipClass1 = null;
        VIP_gradeMath vipClass2 = null;
        // 查找对应的VIP班级
        for (int i = 0; i < g.length; i++) {
            if (g[i] instanceof VIP_gradeMath && g[i].cnum.equals(class1)) {
                vipClass1 = (VIP_gradeMath) g[i];
            }
            if (g[i] instanceof VIP_gradeMath && g[i].cnum.equals(class2)) {
                vipClass2 = (VIP_gradeMath) g[i];
            }
        }

        if (vipClass1 == null || vipClass2 == null) {
            System.out.println("错误：指定的班级不存在或不是VIP班级！");
            return;
        }

        // 调用交换学生方法
        vipClass1.exchangestu(vipClass2);
    }
}