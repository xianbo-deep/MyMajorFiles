package Homework.test5.Cust;

public class CurrentUser {
    private static Cust loggedInUser;

    public static void setUser(Cust user) {
        loggedInUser = user;
    }

    public static Cust getUser() {
        return loggedInUser;
    }

    public static void clear() {
        loggedInUser = null;
    }
}