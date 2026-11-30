// Node structure for the BST
class BSTNode {
    int data;
    BSTNode left;
    BSTNode right;

    public BSTNode(int value) {
        this.data = value;
        this.left = null;
        this.right = null;
    }
}

public class BinarySearchTree {
    BSTNode root;

    public BinarySearchTree() {
        this.root = null;
    }

    //Balance the BST
    private Node balance(Node n){
    	int bf = Node
    }

    // Insert a key into the BST
    public void insert(int key) {
        root = insertRecursive(root, key);
    }

    private BSTNode insertRecursive(BSTNode current, int key) {
        if (current == null) {
            return new BSTNode(key);
        }

        if (key < current.data) {
            current.left = insertRecursive(current.left, key);
        } else if (key > current.data) {
            current.right = insertRecursive(current.right, key);
        }
        // Duplicate keys are ignored in this implementation

        return current;
    }

    // Search for a key in the BST
    public boolean search(int key) {
        return searchRecursive(root, key);
    }

    private boolean searchRecursive(BSTNode current, int key) {
        if (current == null) {
            return false;
        }
        if (key == current.data) {
            return true;
        }
        return key < current.data
            ? searchRecursive(current.left, key)
            : searchRecursive(current.right, key);
    }

    public void remove(int x) throws Exception {
    	root = remove(x, root);
    }

    private Node remove(int x, Node n) throws Exception {
    
	    if (n == null) throw new Exception ("Not found!");

	    else if (x < n.data)
		    n.left = remove(x, n.left);
	    else if (x > n.data)
		    n.right = remove(x, n.right);
	    else if (n.right == null)
		    n = n.left;
	    else if (n.left == null)
		    n = n.right;
	    else
		    n.left = maxLeft(n, n.left);

	    return (n == null ? null : balance(n));
    	
    }

    private Node maxLeft(Node i, Node j){
    	if (j.right == null){
		i.data = j.data;
		j = j.left;
	} else
		j.right = maxLeft(i, j.right);

	return (j == null ? null : balance(j));
    }
    // In-order traversal (prints BST in sorted order)
    public void inOrder(BSTNode node) {
        if (node == null) return;
        inOrder(node.left);
        System.out.print(node.data + " ");
        inOrder(node.right);
    }

    public static void main(String[] args) {
    }
}
