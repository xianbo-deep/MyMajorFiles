package Homework.test5.Panel;

import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import Homework.test5.Cust.*;

public class Login extends JPanel implements ActionListener {
    JButton loginbutton,resetbutton;
    JTextField accounttextfield;
    JPasswordField passwordtextfield;
    JLabel accountlabel,passwordlabel;
    public Login(){
        setLayout(new GridBagLayout());
        initComponents();
        addComponents();
    }


    private void initComponents(){
        accounttextfield = new JTextField(15);
        passwordtextfield = new JPasswordField(15);

        accountlabel = new JLabel("账号");
        passwordlabel = new JLabel("密码");
        loginbutton = new JButton("登录");
        resetbutton = new JButton("重置");
        loginbutton.addActionListener(this);
        resetbutton.addActionListener(this);
    }

    private void addComponents() {
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(15, 15, 15, 15);
        accounttextfield.setPreferredSize(new Dimension(200, 30));
        passwordtextfield.setPreferredSize(new Dimension(200, 30));
        loginbutton.setPreferredSize(new Dimension(100, 35));
        resetbutton.setPreferredSize(new Dimension(100, 35));
        gbc.anchor = GridBagConstraints.WEST; // 左对齐

        // 第一行：账号标签和输入框
        gbc.gridx = 0;
        gbc.gridy = 0;
        add(accountlabel, gbc);

        gbc.gridx = 1;
        add(accounttextfield, gbc);

        // 第二行：密码标签和输入框
        gbc.gridx = 0;
        gbc.gridy = 1;
        add(passwordlabel, gbc);

        gbc.gridx = 1;
        add(passwordtextfield, gbc);

        // 第三行：按钮
        gbc.gridx = 0;
        gbc.gridy = 2;
        gbc.gridwidth = 2; // 跨两列
        gbc.fill = GridBagConstraints.CENTER; // 按钮居中

        JPanel buttonPanel = new JPanel(new FlowLayout(FlowLayout.CENTER, 10, 0));
        buttonPanel.add(loginbutton);
        buttonPanel.add(resetbutton);
        add(buttonPanel, gbc);
    }

    public void inituser(){
        Cust user = CurrentUser.getUser();
        if(user == null) return ;
        accounttextfield.setText(user.getuserName());
        passwordtextfield.setText("");
    }


    public void actionPerformed(ActionEvent e){
        if(e.getSource() == loginbutton){
            String account = accounttextfield.getText();
            String password = new String(passwordtextfield.getPassword());

            if (account.isEmpty() || password.isEmpty()) {
                JOptionPane.showMessageDialog(this, "账号和密码不能为空", "错误", JOptionPane.ERROR_MESSAGE);
                return;
            }
            else if(CurrentUser.getUser() != null){
                JOptionPane.showMessageDialog(this, "您已经登录");
                return;
            }
            Object[] result = UserManager.login(account, password);
            Cust user = (Cust)result[1];
            if ((int)result[0] == 1) {
                JOptionPane.showMessageDialog(this, "用户名不存在");
            }
            else if((int)result[0] == 3){
                JOptionPane.showMessageDialog(this, "用户已被锁定");
            }
            else if((int)result[0] == 2){
                JOptionPane.showMessageDialog(this, "密码错误，剩余"+((int)result[2])+"次机会重试");
            }else if((int)result[0] == 0){
                CurrentUser.setUser(user);
                clearFields();
                JOptionPane.showMessageDialog(this, "登录成功，欢迎 " + user.getuserName());
            }
        }
        else if(e.getSource() == resetbutton){
            clearFields();
        }

    }
    private void clearFields() {
        accounttextfield.setText("");
        passwordtextfield.setText("");
    }


}
