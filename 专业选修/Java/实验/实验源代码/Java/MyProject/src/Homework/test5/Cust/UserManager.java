package Homework.test5.Cust;


// 静态类
public class UserManager {
    private static int userCount = 0;
    private static final int MAX_USERS = 100;
    private static final Cust[] users = new Cust[MAX_USERS];

    public static Object[] register(String username, int accountId, String password){
        if (userCount >= MAX_USERS) {
            return new Object[]{1, null}; // 1表示用户数量已达上限
        }

        if (findID(accountId)) {
            return new Object[]{2, null}; // 2表示ID重复
        }

        Cust newUser = new Cust(username, accountId, password);
        users[userCount++] = newUser;
        return new Object[]{0, newUser}; // 0表示成功
    }

    public static Object[] login(String username, String password) {
        Cust user = findUser(username);
        if (user == null) {
            return new Object[]{1, null}; // 1表示用户不存在
        }
        int code = user.verifyPWD(password);
        if (code == 3) {
            return new Object[]{3, null}; // 3表示用户被锁定
        }

        else if (code == 2) {
            return new Object[]{2, null,3 - user.times}; // 2表示密码错误
        }

        return new Object[]{0, user}; // 0表示成功
    }

    private static Cust findUser(String username){
        for (int i = 0; i < userCount; i++) {
            if (users[i].getuserName().equals(username)) {
                return users[i];
            }
        }
        return null;
    }

    private static boolean findID(int ID){
        for (int i = 0; i < userCount; i++) {
            if (users[i].getID() == ID) {
                return true;
            }
        }
        return false;
    }

    public static Cust findcust(int ID){
        for (int i = 0; i < userCount; i++) {
            if (users[i].getID() == ID) {
                return users[i];
            }
        }
        return null;
    }
    public int getUserCount() {
        return userCount;
    }
}
