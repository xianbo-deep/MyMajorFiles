package Homework.test2.task3;

import java.util.Scanner;
public class Test {
    public static void main(String args[]) {
        System.out.println("请输入金字塔行数：");
        Scanner sc = new Scanner(System.in);
        int row = sc.nextInt();
        pyramid py = new pyramid(row);
        py.show();
    }
}
