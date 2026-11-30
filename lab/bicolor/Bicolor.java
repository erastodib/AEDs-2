import java.util.Scanner;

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
	public void insert(int x){
		if (root == null) {
			root = new Node(x); // The root is always black
		} else {
			insert(x, null, null, null, root);
		}

		root.color = false; // black
	}

	// INSERT (recursive)
	private void insert(int x, Node ggp, Node gp, Node p, Node n){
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
	public void inOrder(Node n) {
		inOrder(n, new boolean[] { true });
	}

	private void inOrder(Node n, boolean[] first) {
		if (n == null) return;

		inOrder(n.left, first);

    		if (!first[0]) System.out.print(" ");
		int cor = n.color ? 1 : 0;
		System.out.print(n.data + "(cor=" + cor + ")");
		first[0] = false;

		inOrder(n.right, first);
	}


	// MAIN
	public static void main(String[] args) {
		Scanner scanner = new Scanner(System.in);
		int n;

		do {
			Bicolor bicolor = new Bicolor();
			n = scanner.nextInt();
			for (int i = 0; i < n; i++)
				bicolor.insert(scanner.nextInt());
			bicolor.inOrder(bicolor.root);
			System.out.println("");

		} while (n < 15);


	}
}
