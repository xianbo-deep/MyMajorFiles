package Homework.test2.task1;

import java.util.Scanner;
public class Test {
    public static void main(String []args) {
        Scanner sc = new Scanner(System.in);
        System.out.println("Input year is:");
        int year  = sc.nextInt();
        System.out.println("Input month is:");
        int month = sc.nextInt();
        System.out.println("使用数组方法实现：");
        Switchmethod sw = new Switchmethod(year,month);
        sw.show();
        System.out.println("使用switch方法实现：");
        Arraymethod am = new Arraymethod(year,month);
        am.show();
        sc.close();
    }
}
