package Homework.test3.task1;
import java.util.Scanner;
import java.util.StringTokenizer;


public class Test {
    public static void main(String[] args) {
        System.out.println("请输入年份/月份（如2018/5）");
        Scanner input = new Scanner(System.in);
        String str = input.nextLine();
        show(str);
    }
    private static void show (String str){
        StringTokenizer stoken = new StringTokenizer(str,"/");
        if(stoken.hasMoreTokens()) {
            String str1 = stoken.nextToken();
            String str2 = stoken.nextToken();
            calendar getcalendar = new calendar(str1,str2);
            getcalendar.show();
        }
        else{
            System.out.println("您输入的格式有误");
        }
    }
}
