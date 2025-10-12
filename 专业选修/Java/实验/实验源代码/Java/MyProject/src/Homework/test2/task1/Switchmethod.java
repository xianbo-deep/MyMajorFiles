package Homework.test2.task1;

public class Switchmethod {
    int year,month,day;
    public Switchmethod(int year,int month){
        this.year = year;
        this.month = month;
        if(this.isvalid()) {
            switch(this.month) {
                case 1:
                case 3:
                case 5:
                case 7:
                case 8:
                case 10:
                case 12:
                    this.day = 31;
                    break;
                case 2:
                    this.day = (this.ifleapyear() ? 29 : 28);
                    break;
                default:
                    this.day = 30;
                    break;
            }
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
        System.out.println(this.month + "月份的天数为" + this.day + "天");
    }
}