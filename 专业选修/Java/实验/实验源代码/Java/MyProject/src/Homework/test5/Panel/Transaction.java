package Homework.test5.Panel;

import Homework.test5.Cust.CurrentUser;
import Homework.test5.Cust.Cust;
import Homework.test5.Cust.UserManager;

import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;

public class Transaction extends JPanel implements ActionListener {
    JLabel toutlabel,tinlabel,currentbalancelabel,outbalancelabel;
    JTextField touttextfield,tintextfield,currentbalancetextfield,outbalancetextfield;
    JButton submitbutton,resetbutton;
    public Transaction(){
        setLayout(new GridBagLayout());
        initComponents();
        addComponents();
    }

    private void initComponents(){
        tinlabel = new JLabel("转入账号ID");
        toutlabel = new JLabel("转出账号ID");
        currentbalancelabel = new JLabel("当前余额");
        outbalancelabel = new JLabel("转出金额");


        currentbalancetextfield = new JTextField(30);
        outbalancetextfield = new JTextField(30);
        touttextfield = new JTextField(5);
        tintextfield = new JTextField(5);
        currentbalancetextfield.setEditable(false);
        outbalancetextfield.setEditable(true);
        tintextfield.setEditable(true);
        touttextfield.setEditable(false);

        submitbutton = new JButton("转账");
        resetbutton = new JButton("清空");

        submitbutton.addActionListener(this);
        resetbutton.addActionListener(this);
    }

    private void addComponents(){
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(15, 15, 15, 15); // 组件间距
        gbc.anchor = GridBagConstraints.WEST; // 左对齐

        // 第一行：转出账号
        gbc.gridx = 0;
        gbc.gridy = 0;
        add(toutlabel, gbc);

        gbc.gridx = 1;
        add(touttextfield, gbc);

        // 第二行：转入账号
        gbc.gridx = 0;
        gbc.gridy = 1;
        add(tinlabel, gbc);

        gbc.gridx = 1;
        add(tintextfield, gbc);

        // 第三行：当前余额
        gbc.gridx = 0;
        gbc.gridy = 2;
        add(currentbalancelabel, gbc);

        gbc.gridx = 1;
        add(currentbalancetextfield, gbc);

        // 第四行：转出金额
        gbc.gridx = 0;
        gbc.gridy = 3;
        add(outbalancelabel, gbc);

        gbc.gridx = 1;
        add(outbalancetextfield, gbc);

        // 第五行：按钮（保持原有样式）
        gbc.gridx = 0;
        gbc.gridy = 4;
        gbc.gridwidth = 2;
        gbc.anchor = GridBagConstraints.CENTER;

        JPanel buttonPanel = new JPanel(new FlowLayout(FlowLayout.CENTER, 20, 0));
        buttonPanel.setBackground(new Color(240, 240, 240));
        buttonPanel.add(submitbutton);
        buttonPanel.add(resetbutton);
        add(buttonPanel, gbc);
    }

    public void inituser(){
        Cust user = CurrentUser.getUser();

        touttextfield.setText(String.valueOf(user.getID()));
        currentbalancetextfield.setText(String.valueOf(user.getBalance()));
    }
    public void actionPerformed(ActionEvent e){
        if(e.getSource() == submitbutton){
            int tin = Integer.parseInt(tintextfield.getText());
            Cust currentuser = CurrentUser.getUser();
            Cust user = UserManager.findcust(tin);
            if(user == null) {
                JOptionPane.showMessageDialog(this,"转入的用户ID不存在");
            }
            else {
                int code = currentuser.transferTo(user,Integer.parseInt(outbalancetextfield.getText()));
                if(code == 0) {
                    JOptionPane.showMessageDialog(this,"转账成功");
                    inituser();
                }
                else if (code == 1) JOptionPane.showMessageDialog(this,"转账金额不能小于0");
                else if (code == 2) JOptionPane.showMessageDialog(this,"余额不足");
            }
        }
        else if(e.getSource() == resetbutton){
            tintextfield.setText("");
            outbalancetextfield.setText("");
        }
    }
}
