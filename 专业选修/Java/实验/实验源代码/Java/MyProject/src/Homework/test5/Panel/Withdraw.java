package Homework.test5.Panel;

import Homework.test5.Cust.CurrentUser;
import Homework.test5.Cust.Cust;

import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;

public class Withdraw extends JPanel implements ActionListener {
    JLabel Idlabel,currentbalancelabel,withdrawlabel;
    JTextField Idtextfield,currentbalancetextfield,withdrawtextfield;
    JButton submitbutton;
    public Withdraw(){
        setLayout(new GridBagLayout());
        initComponents();
        addComponents();
    }

    private void initComponents(){
        Idlabel = new JLabel("ID");
        withdrawlabel = new JLabel("取款金额");
        currentbalancelabel = new JLabel("当前余额");
        withdrawtextfield = new JTextField(30);
        currentbalancetextfield = new JTextField(30);
        Idtextfield = new JTextField(5);
        Idtextfield.setEditable(false);
        currentbalancetextfield.setEditable(false);
        submitbutton = new JButton("取款");
        submitbutton.addActionListener(this);
    }

    private void addComponents(){
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(15, 15, 15, 15); // 组件间距
        gbc.anchor = GridBagConstraints.WEST; // 左对齐

        // 第一行：ID
        gbc.gridx = 0;
        gbc.gridy = 0;
        add(Idlabel, gbc);

        gbc.gridx = 1;
        add(Idtextfield, gbc);

        // 第二行：当前余额
        gbc.gridx = 0;
        gbc.gridy = 1;
        add(currentbalancelabel, gbc);

        gbc.gridx = 1;
        add(currentbalancetextfield, gbc);

        // 第三行：取款金额
        gbc.gridx = 0;
        gbc.gridy = 2;
        add(withdrawlabel, gbc);

        gbc.gridx = 1;
        add(withdrawtextfield, gbc);

        // 第四行：按钮（居中）
        gbc.gridx = 0;
        gbc.gridy = 3;
        gbc.gridwidth = 2;
        gbc.anchor = GridBagConstraints.CENTER;
        add(submitbutton, gbc);

    }
    public void inituser(){
        Cust user = CurrentUser.getUser();

        currentbalancetextfield.setText(String.valueOf(user.getBalance()));
        Idtextfield.setText(String.valueOf(user.getID()));
    }
    public void actionPerformed(ActionEvent e){
        if(e.getSource() == submitbutton){
            Cust user = CurrentUser.getUser();
            if(user == null){
                JOptionPane.showMessageDialog(this,"您还未登录，请先登录");
                return;
            }
            if(user.withdraw(Integer.parseInt(withdrawtextfield.getText())) == 0){
                JOptionPane.showMessageDialog(this,"取款成功");
                inituser();
            }
            else if(user.withdraw(Integer.parseInt(withdrawtextfield.getText())) == 1){
                JOptionPane.showMessageDialog(this,"取款金额必须为100的整数");
            }
            else if(user.withdraw(Integer.parseInt(withdrawtextfield.getText())) == 2){
                JOptionPane.showMessageDialog(this,"余额不足");
            }
        }
    }
}
