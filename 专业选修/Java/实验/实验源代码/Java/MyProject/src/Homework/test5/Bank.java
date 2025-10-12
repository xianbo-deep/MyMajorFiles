package Homework.test5;

import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;

import Homework.test5.Cust.CurrentUser;
import Homework.test5.Panel.*;

public class Bank extends JFrame implements ActionListener {
    private CardLayout cardLayout;
    private JPanel maincontentpanel;
    private Login loginpanel = new Login();
    private Deposit depositpanel = new Deposit();
    private Register registerpanel= new Register();
    private Transaction transactionpanel = new Transaction();
    private TransactionRecord transactionrecordpanel = new TransactionRecord();
    private User userpanel= new User();
    private Withdraw withdrawpanel = new Withdraw() ;

    public Bank(){
        initWindow();
        initPanel();
    }





    private void initWindow(){
        setTitle("银行管理系统");
        setSize(800, 600);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE); // 设置点击x的时候的关闭方式
        setLocationRelativeTo(null); // 居中显示

        ImageIcon icon = new ImageIcon(getClass().getResource("Bank.png"));
        setIconImage(icon.getImage());
    }
    private void initPanel(){
        JPanel mainPanel = new JPanel(new BorderLayout());
        mainPanel.setBackground(new Color(255, 253, 230)); // 米黄色背景
        mainPanel.setBorder(BorderFactory.createLineBorder(new Color(200, 180, 150), 2));



        //添加功能按钮
        JPanel leftPanel = new JPanel();
        leftPanel.setLayout(new BoxLayout(leftPanel,BoxLayout.Y_AXIS));
        leftPanel.setPreferredSize(new Dimension(150,0));// 设置菜单栏的高度
        leftPanel.setBorder(BorderFactory.createEmptyBorder(10,10,10,10)); // 设置空白像素
        leftPanel.setBackground(new Color(255, 253, 230));// 设置颜色

        //主内容面板
        maincontentpanel = new JPanel();
        cardLayout = new CardLayout();
        maincontentpanel.setLayout(cardLayout);
        maincontentpanel.setBackground(new Color(255, 253, 230));
        maincontentpanel.add(loginpanel,"login");
        maincontentpanel.add(depositpanel,"deposit");
        maincontentpanel.add(registerpanel,"register");
        maincontentpanel.add(transactionpanel,"transaction");
        maincontentpanel.add(transactionrecordpanel,"transactionrecord");
        maincontentpanel.add(userpanel,"user");
        maincontentpanel.add(withdrawpanel,"withdraw");

        mainPanel.add(maincontentpanel, BorderLayout.CENTER);
        mainPanel.add(leftPanel, BorderLayout.WEST);
        add(mainPanel);


        String []buttonnames = {"用户登录","用户注册","个人信息","存款操作","取款操作","转账操作","交易记录","退出登录"};
        for(String name: buttonnames){
            JButton button = new JButton(name);
            button.setAlignmentX(Component.CENTER_ALIGNMENT);
            button.setMaximumSize(new Dimension(130, 30));
            button.setMargin(new Insets(5, 5, 5, 5));
            button.addActionListener(this);

            // 设置按钮样式
            button.setBackground(new Color(235, 235, 235));
            button.setBorder(BorderFactory.createCompoundBorder(
                    BorderFactory.createLineBorder(new Color(180, 180, 180)),
                    BorderFactory.createEmptyBorder(5, 10, 5, 10)
            ));

            leftPanel.add(button);
            leftPanel.add(Box.createRigidArea(new Dimension(0, 10)));
        }
    }



    public void actionPerformed(ActionEvent e){
        String command = ((JButton)e.getSource()).getText();

        switch(command) {
            case "用户登录":
                if(CurrentUser.getUser() != null){
                    JOptionPane.showMessageDialog(this,"您已经登录");
                }
                else{
                    cardLayout.show(maincontentpanel, "login");
                    loginpanel.inituser();
                }
                break;
            case "用户注册":
                cardLayout.show(maincontentpanel, "register");
                break;
            case "个人信息":
                if(CurrentUser.getUser() == null) JOptionPane.showMessageDialog(this,"您还未登录");
                else {
                    cardLayout.show(maincontentpanel, "user");
                    userpanel.inituser();
                }
                break;
            case "存款操作":
                if(CurrentUser.getUser() == null) JOptionPane.showMessageDialog(this,"您还未登录");
                else {
                    cardLayout.show(maincontentpanel, "deposit");
                    depositpanel.inituser();
                }
                break;
            case "取款操作":
                if(CurrentUser.getUser() == null) JOptionPane.showMessageDialog(this,"您还未登录");
                else{
                    cardLayout.show(maincontentpanel, "withdraw");
                    withdrawpanel.inituser();
                }
                break;
            case "转账操作":
                if(CurrentUser.getUser() == null) JOptionPane.showMessageDialog(this,"您还未登录");
                else {
                    cardLayout.show(maincontentpanel, "transaction");
                    transactionpanel.inituser();
                }
                break;
            case "交易记录":
                if(CurrentUser.getUser() == null) JOptionPane.showMessageDialog(this,"您还未登录");
                else {
                    cardLayout.show(maincontentpanel, "transactionrecord");
                    transactionrecordpanel.inituser();
                }
                break;
            case "退出登录":
                if(CurrentUser.getUser() == null) JOptionPane.showMessageDialog(this,"您还未登录");
                else {
                    CurrentUser.clear();
                    JOptionPane.showMessageDialog(this, "您已退出登录");
                    cardLayout.show(maincontentpanel, "login");
                }
                break;
        }

    }

    public static void main(String[] args) {
        Bank bank = new Bank();
        bank.setVisible(true);
    }
}
