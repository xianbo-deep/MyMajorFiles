package Homework.test5.Panel;

import Homework.test5.Cust.CurrentUser;
import Homework.test5.Cust.Cust;

import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;

public class TransactionRecord extends JPanel {
    JLabel Idlabel,accountlabel;
    JTextField Idtextfield,accounttextfield;
    JTextArea recordArea;  // 新增的交易记录显示区域
    JScrollPane scrollPane; // 新增的滚动面板

    public TransactionRecord(){
        setLayout(new GridBagLayout());
        initComponents();
        addComponents();
    }
    private void initComponents(){
        Idlabel = new JLabel("账号ID");
        accountlabel = new JLabel("用户名");

        Idtextfield = new JTextField(5);
        accounttextfield = new JTextField(15);
        Idtextfield.setEditable(false);
        accounttextfield.setEditable(false);

        recordArea = new JTextArea(10, 30);
        recordArea.setEditable(false);
        scrollPane = new JScrollPane(recordArea);
    }

    private void addComponents(){
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(15, 15, 15, 15); // 组件间距
        gbc.anchor = GridBagConstraints.WEST; // 左对齐

        // 第一行：账号ID
        gbc.gridx = 0;
        gbc.gridy = 0;
        add(Idlabel, gbc);

        gbc.gridx = 1;
        add(Idtextfield, gbc);

        // 第二行：用户名
        gbc.gridx = 0;
        gbc.gridy = 1;
        add(accountlabel, gbc);

        gbc.gridx = 1;
        add(accounttextfield, gbc);

        // 第三行：交易记录（跨两列）
        gbc.gridx = 0;
        gbc.gridy = 2;
        gbc.gridwidth = 2;
        gbc.fill = GridBagConstraints.BOTH;
        gbc.weightx = 1.0;
        gbc.weighty = 1.0;
        add(scrollPane, gbc);
    }
    public void inituser(){
        Cust user = CurrentUser.getUser();

        Idtextfield.setText(String.valueOf(user.getID()));
        accounttextfield.setText(user.getuserName());
        StringBuilder records = new StringBuilder();
        String[] transactions = user.getTransactions();
        if (transactions != null) {
            for (String trans : transactions) {
                if (trans != null) {
                    records.append(trans).append("\n");
                }
            }
        }
        recordArea.setText(records.toString());
     }

}
