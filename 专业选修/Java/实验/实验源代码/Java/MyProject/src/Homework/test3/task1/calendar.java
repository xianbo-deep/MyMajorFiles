package Homework.test3.task1;
import java.util.Calendar;
public class calendar {
    int year;
    int month;
    int day;
    public calendar(String str1,String str2){
        this.year = Integer.parseInt(str1);
        this.month = Integer.parseInt(str2);
    }
    public void show() {
        System.out.println(this.year + "年" + this.month + "月日历");
        System.out.println(" 日 一 二 三 四 五 六");
        Calendar time = Calendar.getInstance();
        time.set(this.year, this.month - 1, 1);
        days();
        int week = time.get(Calendar.DAY_OF_WEEK) - 1;
        String []a = new String[week + this.day];
        for (int i = 0; i < week; i++) a[i] = "**";
        for (int i = week, n = 1; i < week + this.day; i++, n++) {
            if (i < 10) a[i] = String.valueOf(n) + " ";
            else a[i] = String.valueOf(n);
        }
        for(int i = 0;i<a.length;i++) {
            if(i % 7 ==0) System.out.println("");
            System.out.print(" "+a[i]);
        }
    }
    private boolean ifleapyear(){return(this.year % 4 == 0 && this.year % 100 != 0)|| this.year % 400 == 0;}
    private void days(){
        switch(this.month){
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
