package Homework.test5.Panel;

import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import Homework.test5.Cust.*;

public class User extends JPanel implements ActionListener {
    JLabel accountlabel,Idlabel,balancelabel,oldPWDlabel,newPWDlabel;
    JTextField accounttextfield,Idtextfield,balancetextfield,oldPWDtextfield,newPWDtextfield;
    JButton resetpwdbutton,confirmbutton;


    public User(){
        setLayout(new GridBagLayout());
        initComponents();
        addComponents();
    }

    private void initComponents(){
        accountlabel = new JLabel("账户名");
        Idlabel = new JLabel("ID");
        balancelabel = new JLabel("余额");
        Idtextfield = new JTextField(5);
        accounttextfield = new JTextField(15);
        balancetextfield = new JTextField(30);
        accounttextfield.setEditable(false);
        Idtextfield.setEditable(false);
        balancetextfield.setEditable(false);
        resetpwdbutton = new JButton("重置密码");
        resetpwdbutton.addActionListener(this);

    }

    private void addComponents(){
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(15, 15, 15, 15); // 组件间距
        gbc.anchor = GridBagConstraints.WEST; // 左对齐

        // 第一行：账户名
        gbc.gridx = 0;
        gbc.gridy = 0;
        add(accountlabel, gbc);

        gbc.gridx = 1;
        add(accounttextfield, gbc);

        // 第二行：ID
        gbc.gridx = 0;
        gbc.gridy = 1;
        add(Idlabel, gbc);

        gbc.gridx = 1;
        add(Idtextfield, gbc);

        // 第三行：余额
        gbc.gridx = 0;
        gbc.gridy = 2;
        add(balancelabel, gbc);

        gbc.gridx = 1;
        add(balancetextfield, gbc);

        // 第四行：按钮（居中）
        gbc.gridx = 0;
        gbc.gridy = 3;
        gbc.gridwidth = 2;
        gbc.anchor = GridBagConstraints.CENTER;
        add(resetpwdbutton, gbc);
    }

    public void inituser(){
        Cust user = CurrentUser.getUser();
        if(user == null)
        {
            accounttextfield.setText("");
            Idtextfield.setText("");
            balancetextfield.setText("");
            JOptionPane.showMessageDialog(this,"您还未登录，请先登录");
            return;
        }
        accounttextfield.setText(user.getuserName());
        Idtextfield.setText(String.valueOf(user.getID()));
        balancetextfield.setText(String.valueOf(user.getBalance()));
    }


    private void resetPWD(){
        oldPWDlabel = new JLabel("请输入旧密码");
        newPWDlabel = new JLabel("请输入新密码");
        oldPWDtextfield = new JTextField(15);
        newPWDtextfield = new JTextField(15);
        confirmbutton = new JButton("确认修改");
        confirmbutton.addActionListener(this);

        add(oldPWDlabel);
        add(oldPWDtextfield);
        add(newPWDlabel);
        add(newPWDtextfield);
        add(confirmbutton);
    }

    public void actionPerformed(ActionEvent e){
        if(e.getSource() == resetpwdbutton){
            Cust user = CurrentUser.getUser();
            if(user == null) {
                JOptionPane.showMessageDialog(this,"您还未登录，请先登录");
                return;
            }


            JPanel pwdPanel = new JPanel(new GridLayout(2, 2, 5, 5));
            JPasswordField oldPWD = new JPasswordField(15);
            JPasswordField newPWD = new JPasswordField(15);
            pwdPanel.add(new JLabel("旧密码:"));
            pwdPanel.add(oldPWD);
            pwdPanel.add(new JLabel("新密码:"));
            pwdPanel.add(newPWD);

            int result = JOptionPane.showConfirmDialog(this, pwdPanel,
                    "修改密码", JOptionPane.OK_CANCEL_OPTION);

            if(result == JOptionPane.OK_OPTION) {
                if(user.confirmoldPWD(new String(oldPWD.getPassword()))) {
                    user.changePWD(new String(newPWD.getPassword()));
                    JOptionPane.showMessageDialog(this,"修改成功");
                } else {
                    JOptionPane.showMessageDialog(this,"旧密码不正确");
                }
            }
        }
    }
}
