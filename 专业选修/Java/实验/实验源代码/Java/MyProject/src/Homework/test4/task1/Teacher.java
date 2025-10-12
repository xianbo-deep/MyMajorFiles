package Homework.test4.task1;

public class Teacher {
    int numberone,numbertwo;
    String operator = "";
    boolean right;
    public int givenumberone(int n) {
        numberone = (int)(Math.random() * n);
        return numberone;
    }
    public int givenumbertwo(int n) {
        numbertwo = (int)(Math.random() * n) + 1;
        return numbertwo;
    }
    public String giveOperator() {
        double d = Math.random();
        if(d < 0.25)
            operator = "+";
        else if(d < 0.5)
            operator = "-";
        else if(d < 0.75)
            operator = "*";
        else
            operator = "/";
        return operator;
    }
    public boolean getRight(double answer) {
        if(operator.equals("+") == true) {
            if(answer == (double)(numberone + numbertwo))
                right = true;
            else
                right = false;
        }
        if(operator.equals("-") == true) {
            if(answer == (double)(numberone - numbertwo))
                right = true;
            else
                right = false;
        }
        if(operator.equals("/") == true) {
            double result = (double) numberone/numbertwo;
            result = Math.floor(result * 100) / 100;
            right = Math.abs(result - answer) < 0.001;
            return right;
        }
        if(operator.equals("*") == true) {
            if(answer == (double)(numberone * numbertwo))
                right = true;
            else
                right = false;
        }
        return right;
    }
}

