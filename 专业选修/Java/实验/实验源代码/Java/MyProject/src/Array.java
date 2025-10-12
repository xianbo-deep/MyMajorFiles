public class Array {

}
class ArrayUtil{
    public static String printArr(int arr []){
        StringBuilder sb = new StringBuilder();
        sb.append('[');
        for(int i = 0;i < arr.length;i ++){
            sb.append(arr[i]);
            sb.append(',');
        }
        sb.append(']');
        return sb.toString();
    }
    public static double getAerage(int arr[]){
        double score = 0;
        for(int i = 0;i < arr.length;i++){
            score += arr[i];
        }
        return score / arr.length;
    }
}