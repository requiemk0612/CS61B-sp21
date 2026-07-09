package randomizedtest;

import edu.princeton.cs.algs4.StdRandom;
import org.junit.Test;
import static org.junit.Assert.*;

public class testThreeAddThreeRemove {
     public static void main(String[] args) {
         AListNoResizing<Integer> list1 = new AListNoResizing<>();
         BuggyAList<Integer> list2 = new BuggyAList<>();

         int[] items = {4, 5, 6};
         for (int item : items) {
             list1.addLast(item);
             list2.addLast(item);
         }

         for (int i = 0; i < 3; i++) {
             int item1 = list1.removeLast();
             int item2 = list2.removeLast();
             System.out.println(item1);
             System.out.println(item2);
             System.out.println((item1 == item2));
         }

     }
}
