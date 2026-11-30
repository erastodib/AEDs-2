import java.util.ArrayList;
import java.util.Collections;
import java.util.Random;
import java.util.TreeSet;

public class AVL_Tree_check_Addon {
    // NODE
    private static class Node {
        private int data;
        private Node left, right;
        private int lvl; // height: empty subtree = -1; leaf = 0

        public Node(int value) {
            data = value;
            left = right = null;
            lvl = 0;
        }
    }

    private Node root;

    private static int getLvl(Node n) {
        return (n == null) ? -1 : n.lvl;
    }

    private static void setLvl(Node n) {
        if (n != null)
            n.lvl = 1 + Math.max(getLvl(n.left), getLvl(n.right));
    }

    // Balance factor = height(right) - height(left)
    private static int getBF(Node n) {
        return (n == null) ? 0 : getLvl(n.right) - getLvl(n.left);
    }

    public AVL_Tree_check_Addon() {
        root = null;
    }

    // INSERT (RECURSIVE)
    public void insert(int x) throws Exception {
        root = insert(x, root);
    }

    private Node insert(int x, Node n) throws Exception {
        if (n == null) {
            n = new Node(x);
        } else if (x < n.data) {
            n.left = insert(x, n.left);
        } else if (x > n.data) {
            n.right = insert(x, n.right);
        } else {
            throw new Exception("Duplicate element!");
        }

        return balance(n);
    }

    // BALANCE
    private Node balance(Node n) {
        if (n == null)
            return null;

        int bf = getBF(n);

        if (bf > 1) { // right-heavy
            if (getBF(n.right) < 0) // right-left case
                n.right = rotateRight(n.right);
            n = rotateLeft(n);
        } else if (bf < -1) { // left-heavy
            if (getBF(n.left) > 0) // left-right case
                n.left = rotateLeft(n.left);
            n = rotateRight(n);
        } else {
            setLvl(n);
        }

        return n;
    }

    // ROTATIONS
    private Node rotateLeft(Node n) {
        Node nRight = n.right;
        Node nRightLeft = nRight.left;

        nRight.left = n;
        n.right = nRightLeft;

        setLvl(n);
        setLvl(nRight);
        return nRight;
    }

    private Node rotateRight(Node n) {
        Node nLeft = n.left;
        Node nLeftRight = n.left.right;

        nLeft.right = n;
        n.left = nLeftRight;

        setLvl(n);
        setLvl(nLeft);
        return nLeft;
    }

    // SEARCH (ITERATIVE)
    public boolean searchIt(int x) {
        Node n = root;

        while (n != null && x != n.data)
            n = (x < n.data) ? n.left : n.right;

        return n != null;
    }

    // REMOVE
    public void remove(int x) throws Exception {
        root = remove(x, root);
    }

    private Node remove(int x, Node n) throws Exception {
        if (n == null) {
            throw new Exception("Not found!");
        } else if (x < n.data) {
            n.left = remove(x, n.left);
        } else if (x > n.data) {
            n.right = remove(x, n.right);
        } else if (n.right == null) {
            n = n.left;
        } else if (n.left == null) {
            n = n.right;
        } else {
            n.left = maxLeft(n, n.left);
        }

        return balance(n);
    }

    // Removes the maximum node from the left subtree and copies its value to i.
    private Node maxLeft(Node i, Node j) {
        if (j.right == null) {
            i.data = j.data;
            j = j.left;
        } else {
            j.right = maxLeft(i, j.right);
        }

        return balance(j);
    }

    // TREE TRAVERSALS
    public void inOrder() {
        inOrder(root);
    }

    private void inOrder(Node n) {
        if (n != null) {
            inOrder(n.left);
            System.out.print(n.data + " ");
            inOrder(n.right);
        }
    }

    public void postOrder() {
        postOrder(root);
    }

    private void postOrder(Node n) {
        if (n != null) {
            postOrder(n.left);
            postOrder(n.right);
            System.out.print(n.data + " ");
        }
    }

    public void preOrder() {
        preOrder(root);
    }

    private void preOrder(Node n) {
        if (n != null) {
            System.out.print(n.data + " ");
            preOrder(n.left);
            preOrder(n.right);
        }
    }

    // TREE HEIGHT (stored at root; O(1))
    // Empty tree = -1; leaf = 0
    public int getHeight() {
        return getLvl(root);
    }

    // GET MAXIMUM
    public int getMax() throws Exception {
        if (root == null)
            throw new Exception("Árvore vazia!");

        Node n = root;
        while (n.right != null)
            n = n.right;

        return n.data;
    }

    // GET MINIMUM
    public int getMin() throws Exception {
        if (root == null)
            throw new Exception("Árvore vazia!");

        Node n = root;
        while (n.left != null)
            n = n.left;

        return n.data;
    }

    // RANDOM TREE
    // Adds 30 distinct values in [0, 99] to the current tree.
    // Throws before modifying the tree if fewer than 30 values are available.
    public void randomTree() throws Exception {
        ArrayList<Integer> available = new ArrayList<>();

        for (int value = 0; value < 100; value++) {
            if (!searchIt(value))
                available.add(value);
        }

        if (available.size() < 30)
            throw new IllegalStateException(
                "Not enough unused values in [0, 99] to add 30 nodes."
            );

        Collections.shuffle(available, new Random(0));
        for (int i = 0; i < 30; i++)
            insert(available.get(i));
    }

    // AVL INVARIANT CHECKER
    // Checks BST ordering, AVL balance, and stored heights.
    public boolean isValidAVL() {
        return checkAVL(root, Long.MIN_VALUE, Long.MAX_VALUE) != -2;
    }

    // Returns calculated subtree height, or -2 if an invariant is violated.
    private int checkAVL(Node n, long min, long max) {
        if (n == null)
            return -1;

        // Strict BST ordering (duplicates are not allowed).
        if (n.data <= min || n.data >= max)
            return -2;

        int leftHeight = checkAVL(n.left, min, n.data);
        if (leftHeight == -2)
            return -2;

        int rightHeight = checkAVL(n.right, n.data, max);
        if (rightHeight == -2)
            return -2;

        // AVL balance condition.
        if (Math.abs(rightHeight - leftHeight) > 1)
            return -2;

        // Stored node height must match the calculated height.
        int calculatedHeight = 1 + Math.max(leftHeight, rightHeight);
        if (n.lvl != calculatedHeight)
            return -2;

        return calculatedHeight;
    }

    // RANDOMIZED TEST
    // Verifies AVL invariants and membership against a TreeSet reference.
    private static void stressTest(int operationCount) throws Exception {
        AVL_Tree_check_Addon tree = new AVL_Tree_check_Addon();
        TreeSet<Integer> reference = new TreeSet<>();
        Random random = new Random(42);

        for (int i = 0; i < operationCount; i++) {
            int value = random.nextInt(1000);
            boolean inserting = random.nextBoolean();

            if (inserting) {
                boolean expectedNew = reference.add(value);
                try {
                    tree.insert(value);
                    if (!expectedNew)
                        throw new IllegalStateException("Tree accepted duplicate " + value);
                } catch (Exception e) {
                    if (expectedNew)
                        throw new IllegalStateException("Unexpected insertion failure for " + value, e);
                }
            } else {
                boolean expectedPresent = reference.remove(value);
                try {
                    tree.remove(value);
                    if (!expectedPresent)
                        throw new IllegalStateException("Tree removed missing value " + value);
                } catch (Exception e) {
                    if (expectedPresent)
                        throw new IllegalStateException("Unexpected removal failure for " + value, e);
                }
            }

            if (!tree.isValidAVL())
                throw new IllegalStateException("AVL invariant failed at operation " + (i + 1));

            // Verify membership against the reference set after every operation.
            for (int candidate = 0; candidate < 1000; candidate++) {
                if (tree.searchIt(candidate) != reference.contains(candidate))
                    throw new IllegalStateException(
                        "Membership mismatch at operation " + (i + 1) +
                        " for value " + candidate
                    );
            }
        }

        System.out.println("Stress test passed: " + operationCount + " operations.");
    }

    // MAIN
    public static void main(String[] args) {
        AVL_Tree_check_Addon tree = new AVL_Tree_check_Addon();

        try {
            int[] values = {50, 30, 20, 40, 70, 60, 80};
            for (int value : values) {
                tree.insert(value);
                if (!tree.isValidAVL())
                    throw new IllegalStateException("AVL invariant failed after inserting " + value);
            }

            System.out.print("In-order: ");
            tree.inOrder();
            System.out.println();

            System.out.print("Pre-order: ");
            tree.preOrder();
            System.out.println();

            System.out.print("Post-order: ");
            tree.postOrder();
            System.out.println();

            System.out.println("Height: " + tree.getHeight());
            System.out.println("Search 40: " + tree.searchIt(40));
            System.out.println("Search 90: " + tree.searchIt(90));
            System.out.println("Minimum: " + tree.getMin());
            System.out.println("Maximum: " + tree.getMax());
            System.out.println("AVL valid: " + tree.isValidAVL());

            tree.remove(20); // leaf
            if (!tree.isValidAVL())
                throw new IllegalStateException("AVL invariant failed after removing 20");

            tree.remove(50); // node with two children
            if (!tree.isValidAVL())
                throw new IllegalStateException("AVL invariant failed after removing 50");

            System.out.print("After removing 20 and 50: ");
            tree.inOrder();
            System.out.println();
            System.out.println("Height after removals: " + tree.getHeight());
            System.out.println("AVL valid after removals: " + tree.isValidAVL());

            AVL_Tree_check_Addon randomTree = new AVL_Tree_check_Addon();
            randomTree.randomTree();
            System.out.print("Random AVL (30 values from [0, 99]): ");
            randomTree.inOrder();
            System.out.println();
            System.out.println("Random tree height: " + randomTree.getHeight());
            System.out.println("Random tree AVL valid: " + randomTree.isValidAVL());

            stressTest(1000);

        } catch (Exception e) {
            System.out.println("Error: " + e.getMessage());
            e.printStackTrace();
        }
    }
}
