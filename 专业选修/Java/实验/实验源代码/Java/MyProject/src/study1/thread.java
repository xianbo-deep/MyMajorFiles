package study1;
import java.lang.Thread;
public class thread extends Thread{
    public static void main(String[] args) {
        thread t1 = new thread("奇数",1,2,10);
        thread t2 = new thread("偶数",2,2,10);
        t1.start();
        t2.start();
    }
    int start = 0,speed,max;
    public thread(String name,int start,int speed,int max){
        super(name);
        this.speed = speed;
        this.max = max;
        this.start = start;
    }
    public void run(){
        int i = start;
        while(i<max){
            System.out.println(getName()+":"+i+" ");
            i+=speed;
            try {
                Thread.sleep((int)(Math.random() * 1000));
            }
            catch(Exception e){

            }

        }
        System.out.println(getName()+"end!");
    }
}
