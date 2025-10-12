package Homework.test3.task3;

class ClassLoaderParent {
    static {
        System.out.println("我正在执行父类静态块");
    }
    public static int age1 = getWeight1();
    public String name1 = getName1();
    public ClassLoaderParent(){
        System.out.println("正在执行父类构造方法");
    }
    public static int getWeight1() {
        System.out.println("正在给父类类变量Weight1赋值，getWeight1()");
        return 1;
    }
    public static String getName1() {
        System.out.println("正在给父类实例变量Name1赋值，getName1()");
        return "ecust";
    }
    {
        System.out.println("正在执行父类实例块");
    }
}
class ClassLoaderChild extends ClassLoaderParent {
    static {
        System.out.println("我正在执行子类静态块");
    }
    public static int age2 = getWeight2();
    public String name2 = getName2();
    public ClassLoaderChild(){
        System.out.println("正在执行子类构造方法");
    }
    public static int getWeight2() {
        System.out.println("正在给子类类变量Weight2赋值，getWeight2()");
        return 1;
    }
    public static String getName2() {
        System.out.println("正在给子类实例变量Name2赋值，getName2()");
        return "ecust";
    }
    {
        System.out.println("正在执行子类实例块");
    }
}

public class Test {
    public static void main(String []args) {
        ClassLoaderChild c1 ;
        System.out.println("--------before new----------");
        c1 = new ClassLoaderChild();
        System.out.println("--------after new----------");
    }
}