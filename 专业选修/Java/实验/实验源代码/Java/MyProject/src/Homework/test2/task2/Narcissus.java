package Homework.test2.task2;

public class Narcissus {
    public void show() {
        int k = 0;
        for(int i = 100;i <= 999;i++) {
            if(this.find(i)) {
                System.out.print(i+" ");
                k++;
                if(k % 2 == 0) System.out.println();
            }
        }
        System.out.println("已输出所有水仙花数");
    }
    private boolean find(int num) {
        int i = num / 100;
        int j = num / 10 % 10;
        int k = num % 10;
        return i*i*i + j*j*j + k*k*k == num;
    }
}
