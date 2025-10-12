import java.util.Scanner;
public class AreaAndLength {
    public static void main(String[] args) {
        int x,y,z,Tlength;
        double T_area;
        Scanner input = new Scanner(System.in);
        System.out.println("请输入第一条边边长：");
        x = input.nextInt();
        System.out.println("请输入第二条边边长：");
        y = input.nextInt();
        System.out.println("请输入第三条边边长：");
        z = input.nextInt();
        Triangle MyTriangle = new Triangle(x,y,z);
        if(MyTriangle.isTriangle()){
            Tlength = MyTriangle.getTriangleLength();
            T_area = MyTriangle.getTriangleArea();
            System.out.println("三角形的周长为：" + Tlength);
            System.out.println("三角形的面积为：" + T_area);
        }
        else{
            System.out.println("三角形构建不成功");
        }
    }
}

class Triangle{
    int a,b,c;
    boolean boo;
    public Triangle(int x,int y,int z){
        this.a = x;
        this.b = y;
        this.c = z;
    }

    public boolean isTriangle(){
        boo = (a + b > c) && (b + c > a) && (a + c > b );
        return boo;
    }

    public int getTriangleLength() {
        return (a + b + c);
    }

    public double getTriangleArea(){
        if(boo) {
            double p = getTriangleLength() / 2.0;
            return Math.sqrt(p*(p-a)*(p-b)*(p-c));
        }
        else{
            return 0;
        }
    }
}