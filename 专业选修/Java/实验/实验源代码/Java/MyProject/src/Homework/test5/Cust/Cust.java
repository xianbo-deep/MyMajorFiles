package Homework.test5.Cust;


public class Cust {
    private final String username;
    private final int ID;
    private String PWD;
    private int balance;    // 账户余额
    private boolean locked;
    public int times;
    private String[] transactions;
    private int transactionCount;
    private static final int MAX_TRANSACTIONS = 100;
    public Cust(String name,int ID,String PWD)	{
        this.username=name;
        this.ID=ID;
        this.balance = (int)(Math.random() * 10000) ;
        this.PWD=PWD;
        this.transactions = new String[MAX_TRANSACTIONS];
        this.transactionCount = 0;
        this.times = 0;
        this.locked = false;
    }
    public String getuserName() {
        return username;
    }

    public int getID() {
        return ID;
    }

    public int getBalance() {
        return balance;
    }

    public int verifyPWD(String inputPWD) {
        if (locked) {
            return 3; // 3表示账户已锁定
        }

        boolean correct = inputPWD.equals(PWD);
        if (!correct) {
            times++;
            if (times >= 3) {
                this.locked = true;
                return 3; // 3表示账户已锁定
            }
            return 2; // 2表示密码错误
        }

        this.times = 0; // 重置错误尝试次数
        return 0; // 0表示验证成功
    }

    public boolean confirmoldPWD(String inputPWD){
        boolean correct = inputPWD.equals(PWD);
        if(!correct){
            return false;
        }
        return true;
    }

    public boolean savebalance(int m){
        if(m % 100 != 0){
            return false;
        }
        this.balance+=m;
        addtransaction("存款: +" + m + " 余额: " + this.balance);
        return true;
    }
    public int withdraw(int m){
//        if(locked) return false;
        if (m <= 0 || m % 100 != 0) return 1;
        if (m > this.balance) return 2;
        this.balance -= m;
        addtransaction("取款: -" + m + " 余额: " + this.balance);
        return 0;
    }
    public void changePWD(String inputPWD){
        PWD=inputPWD;
    }
    private void addtransaction(String record){
        if (transactionCount < MAX_TRANSACTIONS) {
            transactions[transactionCount++] = record;
        } else {
            System.arraycopy(transactions, 1, transactions, 0, MAX_TRANSACTIONS - 1);
            transactions[MAX_TRANSACTIONS - 1] = record;
        }
    }

    public String[] getTransactions() {
        String[] copy = new String[transactionCount];
        System.arraycopy(transactions, 0, copy, 0, transactionCount);
        return copy;
    }

    public int transferTo(Cust recipient, int amount) {
        if (amount <= 0 ) return 1;
        if (amount > this.balance) return 2;

        // 转出方扣款
        this.balance -= amount;
        addtransaction("转给用户ID为 " + recipient.getID() + "的用户" + ": -" + amount + " 余额: " + this.balance);

        // 接收方收款
        recipient.balance += amount;
        recipient.addtransaction("从用户ID为" + this.getID() + "的用户"+" 转入: +" + amount + " 余额: " + recipient.balance);

        return 0;
    }
}

