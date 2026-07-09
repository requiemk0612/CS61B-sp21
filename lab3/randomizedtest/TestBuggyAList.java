package randomizedtest;

import edu.princeton.cs.algs4.StdRandom;

/**
 * Created by hug.
 */
public class TestBuggyAList {
    public static void main(String[] args) {
        AListNoResizing<Integer> L = new AListNoResizing<>();
        BuggyAList<Integer> BL = new BuggyAList<>();

        int N = 50000;
        for (int i = 0; i < N; i += 1) {
            int operationNumber;
            if (L.size() == 0) {
                operationNumber = 0;
            } else { operationNumber = StdRandom.uniform(0, 3); }
            if (operationNumber == 0) {
                // addLast
                int randVal = StdRandom.uniform(0, 100);
                L.addLast(randVal);
                System.out.println("addLast(" + randVal + ")");

                BL.addLast(randVal);
                System.out.println("addLast(" + randVal + ")");
            } else if (operationNumber == 1) {
                // getLast
                int item = L.getLast();
                System.out.println("getLast(" + item + ")");

                int item2 = BL.getLast();
                System.out.println("getLast(" + item2 + ")");
            } else if (operationNumber == 2) {
                //removeLast
                int item = L.removeLast();
                System.out.println("removeLast(" + item + ")");

                int item2 = BL.removeLast();
                System.out.println("removeLast(" + item2 + ")");
            }
        }
    }
}
