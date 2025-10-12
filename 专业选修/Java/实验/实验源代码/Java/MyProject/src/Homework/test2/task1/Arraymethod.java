package Homework.test2.task1;

public class Arraymethod {
    int year,month,day;
    int [] days = {31,28,31,30,31,30,31,31,30,31,30,31};
    public Arraymethod(int year,int month){
        this.year = year;
        this.month = month;
        if(this.isvalid()) {
            days[1] = 29;
        }
    }

    private boolean isvalid() {
        if(this.month < 1 || this.month > 12)
            return false;
        return true;
    }

    private boolean ifleapyear() {
        return (this.year % 4 == 0 && this.year % 100 != 0)|| this.year % 400 == 0;
    }

    public void show() {
        if(!this.isvalid()) {
            System.out.println("您输入的月份无效");
            return;
        }
        System.out.println(this.month + "月份的天数为" + this.days[this.month - 1] + "天");
    }
}
