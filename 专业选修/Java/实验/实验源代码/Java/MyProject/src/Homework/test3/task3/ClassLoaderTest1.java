package Homework.test3.task3;


public class ClassLoaderTest1 {
    public static void main(String[] args) {
        System.out.println("=== 测试1: 基本类加载顺序 ===");

        // 仅声明变量，不会触发类加载
        ClassLoaderChild c1;
        System.out.println("声明变量后，类未加载");

        // 访问静态变量，会触发类加载，但不会实例化
        System.out.println("\n访问静态变量:");
        System.out.println("ClassLoaderChild.age2 = " + ClassLoaderChild.age2);

        // 创建实例，会执行实例初始化
        System.out.println("\n创建实例:");
        c1 = new ClassLoaderChild();

        // 创建第二个实例，静态部分已加载，不会再次执行
        System.out.println("\n创建第二个实例:");
        ClassLoaderChild c2 = new ClassLoaderChild();
    }
}
