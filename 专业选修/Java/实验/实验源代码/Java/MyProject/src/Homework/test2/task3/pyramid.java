package Homework.test2.task3;

public class pyramid {
    int row;
    public pyramid(int row) {
        this.row = row;
    }
    public void show() {
        for(int i = 1;i <= row;i++) {
            for(int j = 0;j < 2*row - i * 2;j++) System.out.print(" ");
            int num = 1;
            for(int j = 0;j < i;j++) {
                System.out.print(num + " ");
                num += 2;
            }
            num -= 4;
            for(int j = 0;j < i - 1;j++) {
                System.out.print(num + " ");
                num -= 2;
            }
            System.out.println();
        }
    }
}
