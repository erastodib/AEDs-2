import java.util.ArrayList;
import java.util.Collections;
import java.util.Random;

public class Bicolor {
    // NODE
    private static class Node {
        private int data;
        private boolean color; // true = RED, false = BLACK
        private Node left, right;

        // Node Constructors
        public Node(int data) {
            this(data, false, null, null); // Black by default
        }

        public Node(int data, boolean color) {
            this(data, color, null, null);
        }

        public Node(int data, boolean color, Node left, Node right) {
            this.data = data;
            this.color = color;
            this.left = left;
            this.right = right;
        }
    }

    private Node root;

    public Bicolor() {
        this.root = null;
    }

    // INSERT (empty)
    public void insert(int x) throws Exception {
        if (root == null) {
            root = new Node(x); // The root is always black
        } else {
            insert(x, null, null, null, root);
        }

        root.color = false; // black
    }

    // INSERT (recursive)
    private void insert(int x, Node ggp, Node gp, Node p, Node n) throws Exception {
        if (n == null) {
            if (x < p.data) {
                n = p.left = new Node(x, true); // red
            } else {
                n = p.right = new Node(x, true); // red
            }

            // Re-balances if the parent is also red (consecutive RED nodes are not allowed)
            if (p.color) {
                balance(ggp, gp, p, n);
            }
        } else {
            if (is4Node(n)) {
                fragment(n);
                if (n == root) {
                    n.color = false;
                } else if (p != null && p.color) {
                    balance(ggp, gp, p, n);
                }
            }

            if (x < n.data) {
                insert(x, gp, p, n, n.left);
            } else if (x > n.data) {
                insert(x, gp, p, n, n.right);
            } else {
                throw new Exception("Duplicate element!");
            }
        }
    }

    // BALANCE
    private void balance(Node ggp, Node gp, Node p, Node n) {
        if (gp == null || p == null) {
            return;
        }

        if (p.data > gp.data) {
            if (n.data > p.data) {
                gp = rotateLeft(gp);
            } else {
                gp = rotateRightLeft(gp);
            }
        } else {
            if (n.data < p.data) {
                gp = rotateRight(gp);
            } else {
                gp = rotateLeftRight(gp);
            }
        }

        if (ggp == null) {
            root = gp;
        } else if (gp.data < ggp.data) {
            ggp.left = gp;
        } else {
            ggp.right = gp;
        }

        gp.color = false; // central element: black
        if (gp.left != null) {
            gp.left.color = true;
        }
        if (gp.right != null) {
            gp.right.color = true;
        }
    }

    // ROTATIONS
    private Node rotateLeft(Node n) {
        Node child = n.right;
        n.right = child.left;
        child.left = n;
        return child;
    }

    private Node rotateRight(Node n) {
        Node child = n.left;
        n.left = child.right;
        child.right = n;
        return child;
    }

    private Node rotateRightLeft(Node n) {
        n.right = rotateRight(n.right);
        return rotateLeft(n);
    }

    private Node rotateLeftRight(Node n) {
        n.left = rotateLeft(n.left);
        return rotateRight(n);
    }

    private boolean is4Node(Node n) {
        return (n.left != null && n.right != null && n.left.color && n.right.color);
    }

    private void fragment(Node n) { // Assuming n is a 4-node
        n.color = true;
        n.left.color = false;
        n.right.color = false;
    }

    // SEARCH (ITERATIVE)
    public boolean searchIt(int x) {
        Node n = root;

        while (n != null && x != n.data) {
            n = (x < n.data) ? n.left : n.right;
        }

        return n != null;
    }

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

    // TREE HEIGHT
    // Empty tree = -1; leaf = 0
    public int getHeight() {
        return getHeight(root);
    }

    private int getHeight(Node n) {
        if (n == null) {
            return -1;
        }
        int leftH = getHeight(n.left);
        int rightH = getHeight(n.right);
        return 1 + Math.max(leftH, rightH);
    }

    // GET MAXIMUM
    public int getMax() throws Exception {
        if (root == null) {
            throw new Exception("Árvore vazia!");
        }

        Node n = root;

        while (n.right != null) {
            n = n.right;
        }

        return n.data;
    }

    // RANDOM TREE
    // Adds 30 distinct values in [0, 99] to the current tree.
    // Throws before modifying the tree if fewer than 30 values
    // are available.
    public void randomTree() throws Exception {
        ArrayList<Integer> available = new ArrayList<>();

        for (int value = 0; value < 100; value++) {
            if (!searchIt(value)) {
                available.add(value);
            }
        }

        if (available.size() < 30) {
            throw new IllegalStateException(
                "Not enough unused values in [0, 99] to add 30 nodes."
            );
        }

        Collections.shuffle(available, new Random(0));

        for (int i = 0; i < 30; i++) {
            insert(available.get(i));
        }
    }

    // MAIN
    public static void main(String[] args) {
        Bicolor bicolor = new Bicolor();

        try {
            bicolor.randomTree();

            System.out.print("In-order: ");
            bicolor.inOrder();
            System.out.println();

            System.out.print("Pre-order: ");
            bicolor.preOrder();
            System.out.println();

            System.out.print("Post-order: ");
            bicolor.postOrder();
            System.out.println();

            System.out.println("Altura: " + bicolor.getHeight());
            System.out.println("Máximo: " + bicolor.getMax());
            System.out.println("Contém 42? " + bicolor.searchIt(42));
            System.out.println("Contém 999? " + bicolor.searchIt(999));

            // Teste de duplicata
            int existente = bicolor.getMax();
            System.out.println("Tentando inserir duplicata (" + existente + ")...");
            bicolor.insert(existente);
        } catch (Exception e) {
            System.out.println("Exceção capturada: " + e.getMessage());
        }
    }
}
