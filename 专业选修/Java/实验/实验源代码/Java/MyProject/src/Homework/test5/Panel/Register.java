package Homework.test5.Panel;

import javax.swing.*;
import java.awt.*;
import java.awt.event.*;
import Homework.test5.Cust.*;
public class Register extends JPanel implements ActionListener{
    private JTextField usernametextfield,Idtextfield;
    private JLabel usernameLabel,IdLabel,password1Label,password2Label;
    private JPasswordField password1textfield, password2textfield;
    private JButton registerbutton,cancelbutton;
    public Register(){
        setLayout(new GridBagLayout());
        initComponents();
        addComponents();

    }
    private void initComponents(){
        // 初始化标签
        usernameLabel = new JLabel("用户名");
        IdLabel = new JLabel("ID");
        password1Label = new JLabel("密码");
        password2Label = new JLabel("确认密码");


        // 初始化输入框
        usernametextfield = new JTextField(15);
        password1textfield = new JPasswordField(15);
        Idtextfield = new JTextField(5);
        password2textfield = new JPasswordField(15);


        // 初始化按钮
        registerbutton = new JButton("注册");
        cancelbutton = new JButton("清空");
        registerbutton.addActionListener(this);
        cancelbutton.addActionListener(this);
    }
    private void addComponents() {
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(15, 15, 15, 15);
        gbc.anchor = GridBagConstraints.WEST; // 左对齐

        // 第一行：用户名
        gbc.gridx = 0;
        gbc.gridy = 0;
        add(usernameLabel, gbc);

        gbc.gridx = 1;
        add(usernametextfield, gbc);

        // 第二行：ID
        gbc.gridx = 0;
        gbc.gridy = 1;
        add(IdLabel, gbc);

        gbc.gridx = 1;
        add(Idtextfield, gbc);

        // 第三行：密码
        gbc.gridx = 0;
        gbc.gridy = 2;
        add(password1Label, gbc);

        gbc.gridx = 1;
        add(password1textfield, gbc);

        // 第四行：确认密码
        gbc.gridx = 0;
        gbc.gridy = 3;
        add(password2Label, gbc);

        gbc.gridx = 1;
        add(password2textfield, gbc);

        // 第五行：按钮（居中）
        gbc.gridx = 0;
        gbc.gridy = 4;
        gbc.gridwidth = 2;
        gbc.anchor = GridBagConstraints.CENTER;

        JPanel buttonPanel = new JPanel(new FlowLayout(FlowLayout.CENTER, 20, 0));
        buttonPanel.add(registerbutton);
        buttonPanel.add(cancelbutton);
        add(buttonPanel, gbc);
    }
    public void actionPerformed(ActionEvent e){
        if(e.getSource() == registerbutton){
            if(CurrentUser.getUser() != null){
                JOptionPane.showMessageDialog(this,"请先退出登录后再注册");
                return;
            }
            String username = usernametextfield.getText();
            String password1 = new String(password1textfield.getPassword());
            String password2 = new String(password2textfield.getPassword());
            int id = Integer.parseInt(Idtextfield.getText());
            if(username.isEmpty() || password1.isEmpty()){
                JOptionPane.showMessageDialog(this,"用户名和密码不能同时为空");
            }
            else if(!password1.equals(password2)){
                JOptionPane.showMessageDialog(this,"两次密码输入不一致");
            }
            else{
                Object[] result = UserManager.register(username,id,password1);
                Cust user = (Cust) result[1];
                if((int)result[0] == 1){
                    JOptionPane.showMessageDialog(this,"用户数量已达上限");
                }
                else if((int)result[0] == 2){
                    JOptionPane.showMessageDialog(this,"ID重复");
                }
                else if((int)result[0] == 0) {
                    JOptionPane.showMessageDialog(this, "注册成功");
                    clearFields();
                }
            }
        }
        else if(e.getSource() == cancelbutton){
            clearFields();
        }
    }
    private void clearFields() {
        usernametextfield.setText("");
        Idtextfield.setText("");
        password1textfield.setText("");
        password2textfield.setText("");
    }
}
