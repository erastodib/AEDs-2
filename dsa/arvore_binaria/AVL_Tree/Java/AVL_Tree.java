import java.util.ArrayList;
import java.util.Collections;
import java.util.Random;

public class AVL_Tree {
    // NODE
    private static class Node {
        private int data;
        private Node left, right;
        private int lvl; // height: null = -1, leaf = 0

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

    public AVL_Tree() {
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

        while (n != null && x != n.data) {
            n = (x < n.data) ? n.left : n.right;
        }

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

    // Removes the maximum node from the left subtree
    // and copies its value to i.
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

    // IN-ORDER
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

    // POST-ORDER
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

    // PRE-ORDER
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

    // TREE HEIGHT (O(1) using stored node heights)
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
    // Throws before modifying the tree if fewer than 30 values
    // are available.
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

    // MAIN
    public static void main(String[] args) {
        AVL_Tree tree = new AVL_Tree();

        try {
            int[] values = {50, 30, 20, 40, 70, 60, 80};

            for (int value : values)
                tree.insert(value);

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

            tree.remove(20); // leaf
            tree.remove(50); // node with two children

            System.out.print("After removing 20 and 50: ");
            tree.inOrder();
            System.out.println();

            System.out.println("Height after removals: "
                               + tree.getHeight());

            AVL_Tree random = new AVL_Tree();
            random.randomTree();

            System.out.print("Random AVL (30 values from [0, 99]): ");
            random.inOrder();
            System.out.println();

            System.out.println("Random tree height: "
                               + random.getHeight());

        } catch (Exception e) {
            System.out.println("Error: " + e.getMessage());
        }
    }
}
