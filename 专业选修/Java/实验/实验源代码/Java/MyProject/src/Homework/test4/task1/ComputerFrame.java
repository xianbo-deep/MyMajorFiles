package Homework.test4.task1;
import java.awt.*;
import java.awt.event.*;
import javax.swing.*;
public class ComputerFrame extends JFrame implements ActionListener {
    static JTextField textOne,textTwo,textResult;
    static JButton getProblem,giveAnswer;
    static JLabel operatorLabel,message,tip;
    static Teacher teacher = new Teacher();
    static ComputerFrame mainJFrame = new ComputerFrame();
    public static void main(String []args) {
        mainJFrame.setTitle("算数测试");
        Container container = mainJFrame.getContentPane();
        container.setLayout(new FlowLayout());
        textOne = new JTextField(10);
        textTwo = new JTextField(10);
        textResult = new JTextField(10);
        operatorLabel = new JLabel("+");
        tip = new JLabel("结果为小数，保留两位小数，不进行四舍五入");
        message = new JLabel("你还没有回答呢");
        getProblem = new JButton("获取题目");
        giveAnswer = new JButton("确认答案");
        container.add(getProblem);
        container.add(textOne);
        container.add(operatorLabel);
        container.add(textTwo);
        container.add(new JLabel("="));
        container.add(textResult);
        container.add(giveAnswer);
        container.add(message);
        container.add(tip);
        textResult.requestFocus();
        textOne.setEditable(false);
        textTwo.setEditable(false);
        getProblem.addActionListener(mainJFrame);
        giveAnswer.addActionListener(mainJFrame);
        textResult.addActionListener(mainJFrame);
        mainJFrame.setBounds(100,100,450,100);
        mainJFrame.setVisible(true);
        mainJFrame.validate();
    }
    public void actionPerformed(ActionEvent e) {
        JButton bt = (JButton)e.getSource();
        if(bt == getProblem) {
            String operator = teacher.giveOperator();
            int number1 = teacher.givenumberone(100);
            int number2 = teacher.givenumbertwo(100);
            textOne.setText(""+number1);
            textTwo.setText(""+number2);
            operatorLabel.setText(operator);
            message.setText("请回答    ");
            textResult.setText(null);
        }
        if(bt == giveAnswer) {
            String answer = textResult.getText();
            try {
                double result = Double.parseDouble(answer);
                if(teacher.getRight(result) == true) {
                    message.setText("你回答正确");
                }
                else {
                    message.setText("你回答错误");
                }
            }
            catch(NumberFormatException ex){
                message.setText("请输入数字字符");
            }
        }
        textResult.requestFocus();
        mainJFrame.validate();
    }
}
