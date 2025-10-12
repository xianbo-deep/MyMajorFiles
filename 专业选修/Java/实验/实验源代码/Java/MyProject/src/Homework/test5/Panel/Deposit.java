package Homework.test5.Panel;

import Homework.test5.Cust.CurrentUser;
import Homework.test5.Cust.Cust;

import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;

public class Deposit extends JPanel implements ActionListener {
    JLabel depositlabel,Idlabel,currentbalancelabel;
    JTextField deposittextfield,Idtextfield,currentbalancetextfield;
    JButton submitbutton,resetbutton;
    public Deposit(){
        setLayout(new GridBagLayout());
        initComponents();
        addComponents();
    }

    private void initComponents(){
        Idlabel = new JLabel("ID");
        depositlabel= new JLabel("存款金额");
        currentbalancelabel = new JLabel("当前余额");
        deposittextfield = new JTextField(30);
        currentbalancetextfield = new JTextField(30);
        Idtextfield = new JTextField(5);
        currentbalancetextfield.setEditable(false);
        Idtextfield.setEditable(false);
        submitbutton = new JButton("存款");
        resetbutton = new JButton("清空");
        submitbutton.addActionListener(this);
        resetbutton.addActionListener(this);
    }

    private void addComponents(){
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(15, 15, 15, 15); // 组件间距
        gbc.anchor = GridBagConstraints.WEST; // 左对齐

        // 第一行：存款金额
        gbc.gridx = 0;
        gbc.gridy = 0;
        add(depositlabel, gbc);

        gbc.gridx = 1;
        add(deposittextfield, gbc);

        // 第二行：ID
        gbc.gridx = 0;
        gbc.gridy = 1;
        add(Idlabel, gbc);

        gbc.gridx = 1;
        add(Idtextfield, gbc);

        // 第三行：当前余额
        gbc.gridx = 0;
        gbc.gridy = 2;
        add(currentbalancelabel, gbc);

        gbc.gridx = 1;
        add(currentbalancetextfield, gbc);

        // 第四行：按钮（保持原有样式）
        gbc.gridx = 0;
        gbc.gridy = 3;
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

        Idtextfield.setText(String.valueOf(user.getID()));
        currentbalancetextfield.setText(String.valueOf(user.getBalance()));
    }

    public void actionPerformed(ActionEvent e){
        if(e.getSource() == submitbutton){
            Cust user = CurrentUser.getUser();
            if(user == null){
                JOptionPane.showMessageDialog(this,"您还未登录，请先登录");
                return;
            }
            if(user.savebalance(Integer.parseInt(deposittextfield.getText()))){
                JOptionPane.showMessageDialog(this,"存款成功");
                inituser();
            }
            else{
                JOptionPane.showMessageDialog(this,"存款金额须为100的整数倍");
            }
        }
        else if(e.getSource() == resetbutton){
            clearFields();
        }
    }
    private void clearFields(){
        deposittextfield.setText("");
    }
}
