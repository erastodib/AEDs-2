#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    bool color; // true = RED, false = BLACK
    struct Node *left;
    struct Node *right;
} Node;

typedef struct {
    Node *root;
} Bicolor;

static bool is_red(const Node *n) {
    return n != NULL && n->color;
}

static Node *create_node(int data, bool color, Node *left, Node *right) {
    Node *node = malloc(sizeof(Node));
    if (!node) {
        return NULL;
    }
    node->data = data;
    node->color = color;
    node->left = left;
    node->right = right;
    return node;
}

void bicolor_init(Bicolor *tree) {
    if (tree) {
        tree->root = NULL;
    }
}

static void free_nodes(Node *n) {
    if (!n) {
        return;
    }
    free_nodes(n->left);
    free_nodes(n->right);
    free(n);
}

void bicolor_destroy(Bicolor *tree) {
    if (tree) {
        free_nodes(tree->root);
        tree->root = NULL;
    }
}

// ROTATIONS
static Node *rotate_left(Node *n) {
    Node *child = n->right;
    n->right = child->left;
    child->left = n;
    return child;
}

static Node *rotate_right(Node *n) {
    Node *child = n->left;
    n->left = child->right;
    child->right = n;
    return child;
}

static Node *rotate_right_left(Node *n) {
    n->right = rotate_right(n->right);
    return rotate_left(n);
}

static Node *rotate_left_right(Node *n) {
    n->left = rotate_left(n->left);
    return rotate_right(n);
}

static bool is_4_node(const Node *n) {
    return n && n->left && n->right && n->left->color && n->right->color;
}

static void fragment(Node *n) {
    n->color = true;
    n->left->color = false;
    n->right->color = false;
}

// INSERT BALANCE (top-down 4-node / red-red fixup)
static void balance(Bicolor *tree, Node *ggp, Node *gp, Node *p, Node *n) {
    if (!gp || !p || !n) {
        return;
    }

    if (p->data > gp->data) {
        gp = (n->data > p->data) ? rotate_left(gp) : rotate_right_left(gp);
    } else {
        gp = (n->data < p->data) ? rotate_right(gp) : rotate_left_right(gp);
    }

    if (!ggp) {
        tree->root = gp;
    } else if (gp->data < ggp->data) {
        ggp->left = gp;
    } else {
        ggp->right = gp;
    }

    gp->color = false;
    if (gp->left) {
        gp->left->color = true;
    }
    if (gp->right) {
        gp->right->color = true;
    }
}

// INSERT (returns 1 on success, 0 on duplicate or allocation failure)
static int insert_rec(Bicolor *tree, int x, Node *ggp, Node *gp, Node *p, Node *n) {
    if (!n) {
        Node *created = create_node(x, true, NULL, NULL);
        if (!created) {
            return 0;
        }

        if (x < p->data) {
            p->left = created;
        } else {
            p->right = created;
        }

        if (p->color) {
            balance(tree, ggp, gp, p, created);
        }
        return 1;
    }

    if (is_4_node(n)) {
        fragment(n);
        if (n == tree->root) {
            n->color = false;
        } else if (p && p->color) {
            balance(tree, ggp, gp, p, n);
        }
    }

    if (x < n->data) {
        return insert_rec(tree, x, gp, p, n, n->left);
    } else if (x > n->data) {
        return insert_rec(tree, x, gp, p, n, n->right);
    } else {
        return 0; // duplicate
    }
}

int bicolor_insert(Bicolor *tree, int x) {
    if (!tree) {
        return 0;
    }

    if (!tree->root) {
        tree->root = create_node(x, false, NULL, NULL);
        return tree->root != NULL;
    }

    int ok = insert_rec(tree, x, NULL, NULL, NULL, tree->root);
    if (tree->root) {
        tree->root->color = false;
    }
    return ok;
}

// PROPER RED-BLACK DELETE
// Rebalances subtree rooted at `parent` when `deleted_from_left` had a
// black node removed. Sets `*need_fix` to 1 if `parent` itself now has a
// deficient black-height that must propagate upward.
static Node *fix_delete_left(Node *parent, int *need_fix) {
    Node *sibling = parent->right;

    // Case 1: Sibling is RED -> rotate left to make sibling BLACK
    if (is_red(sibling)) {
        bool parent_orig = parent->color;
        parent = rotate_left(parent);
        parent->color = sibling->color;
        sibling = parent;
        sibling->color = false;
        parent->left->color = parent_orig;
        parent->left = fix_delete_left(parent->left, need_fix);
        return parent;
    }

    // Sibling is BLACK (or NULL)
    if (!sibling) {
        *need_fix = 1;
        return parent;
    }

    bool s_left_red = is_red(sibling->left);
    bool s_right_red = is_red(sibling->right);

    // Case 2: Sibling is BLACK and has at least one RED child
    if (s_right_red) {
        bool parent_color = parent->color;
        sibling = rotate_left(parent);
        sibling->color = parent_color;
        sibling->left->color = false;
        if (sibling->right) {
            sibling->right->color = false;
        }
        *need_fix = 0;
        return sibling;
    }

    if (s_left_red) {
        bool parent_color = parent->color;
        parent->right = rotate_right(sibling);
        parent->right->color = false;
        if (parent->right->right) {
            parent->right->right->color = true;
        }
        Node *rotated = rotate_left(parent);
        rotated->color = parent_color;
        rotated->left->color = false;
        if (rotated->right) {
            rotated->right->color = false;
        }
        *need_fix = 0;
        return rotated;
    }

    // Case 3: Sibling is BLACK and both of its children are BLACK
    sibling->color = true;
    if (parent->color) {
        parent->color = false;
        *need_fix = 0;
    } else {
        *need_fix = 1;
    }
    return parent;
}

static Node *fix_delete_right(Node *parent, int *need_fix) {
    Node *sibling = parent->left;

    // Case 1: Sibling is RED -> rotate right to make sibling BLACK
    if (is_red(sibling)) {
        bool parent_orig = parent->color;
        parent = rotate_right(parent);
        parent->color = false;
        parent->right->color = parent_orig;
        parent->right = fix_delete_right(parent->right, need_fix);
        return parent;
    }

    if (!sibling) {
        *need_fix = 1;
        return parent;
    }

    bool s_left_red = is_red(sibling->left);
    bool s_right_red = is_red(sibling->right);

    // Case 2: Sibling is BLACK and has at least one RED child
    if (s_left_red) {
        bool parent_color = parent->color;
        Node *rotated = rotate_right(parent);
        rotated->color = parent_color;
        if (rotated->left) {
            rotated->left->color = false;
        }
        rotated->right->color = false;
        *need_fix = 0;
        return rotated;
    }

    if (s_right_red) {
        bool parent_color = parent->color;
        parent->left = rotate_left(sibling);
        parent->left->color = false;
        if (parent->left->left) {
            parent->left->left->color = true;
        }
        Node *rotated = rotate_right(parent);
        rotated->color = parent_color;
        if (rotated->left) {
            rotated->left->color = false;
        }
        rotated->right->color = false;
        *need_fix = 0;
        return rotated;
    }

    // Case 3: Sibling is BLACK and both of its children are BLACK
    sibling->color = true;
    if (parent->color) {
        parent->color = false;
        *need_fix = 0;
    } else {
        *need_fix = 1;
    }
    return parent;
}

static Node *min_node(Node *n) {
    while (n && n->left) {
        n = n->left;
    }
    return n;
}

static Node *delete_rb_rec(Node *n, int x, int *deleted, int *need_fix) {
    if (!n) {
        *need_fix = 0;
        return NULL;
    }

    if (x < n->data) {
        n->left = delete_rb_rec(n->left, x, deleted, need_fix);
        if (*need_fix) {
            n = fix_delete_left(n, need_fix);
        }
        return n;
    }

    if (x > n->data) {
        n->right = delete_rb_rec(n->right, x, deleted, need_fix);
        if (*need_fix) {
            n = fix_delete_right(n, need_fix);
        }
        return n;
    }

    // Found node `n` to delete
    *deleted = 1;

    // Two children: replace with in-order successor and delete successor from right subtree
    if (n->left && n->right) {
        Node *succ = min_node(n->right);
        n->data = succ->data;
        n->right = delete_rb_rec(n->right, succ->data, deleted, need_fix);
        if (*need_fix) {
            n = fix_delete_right(n, need_fix);
        }
        return n;
    }

    // Zero or one child
    Node *child = n->left ? n->left : n->right;
    bool removed_was_black = !n->color;
    free(n);

    if (!removed_was_black) {
        // Removing a RED node never changes black-height
        *need_fix = 0;
        return child;
    }

    // Removing a BLACK node: if child is RED, recolor child BLACK to preserve black-height
    if (is_red(child)) {
        child->color = false;
        *need_fix = 0;
        return child;
    }

    // Removing a BLACK node with no RED child creates a black-height deficit
    *need_fix = 1;
    return child;
}

int bicolor_delete(Bicolor *tree, int x) {
    if (!tree || !tree->root) {
        return 0;
    }
    int deleted = 0;
    int need_fix = 0;
    tree->root = delete_rb_rec(tree->root, x, &deleted, &need_fix);
    if (tree->root) {
        tree->root->color = false;
    }
    return deleted;
}

// SEARCH (ITERATIVE)
bool bicolor_search_it(const Bicolor *tree, int x) {
    if (!tree) {
        return false;
    }

    Node *n = tree->root;
    while (n && x != n->data) {
        n = (x < n->data) ? n->left : n->right;
    }

    return n != NULL;
}

// TRAVERSALS
static void in_order_rec(const Node *n) {
    if (n) {
        in_order_rec(n->left);
        printf("%d ", n->data);
        in_order_rec(n->right);
    }
}

void bicolor_in_order(const Bicolor *tree) {
    if (tree) {
        in_order_rec(tree->root);
    }
}

static void post_order_rec(const Node *n) {
    if (n) {
        post_order_rec(n->left);
        post_order_rec(n->right);
        printf("%d ", n->data);
    }
}

void bicolor_post_order(const Bicolor *tree) {
    if (tree) {
        post_order_rec(tree->root);
    }
}

static void pre_order_rec(const Node *n) {
    if (n) {
        printf("%d ", n->data);
        pre_order_rec(n->left);
        pre_order_rec(n->right);
    }
}

void bicolor_pre_order(const Bicolor *tree) {
    if (tree) {
        pre_order_rec(tree->root);
    }
}

// TREE HEIGHT (Empty tree = -1; leaf = 0)
static int get_height_rec(const Node *n) {
    if (!n) {
        return -1;
    }
    int left_h = get_height_rec(n->left);
    int right_h = get_height_rec(n->right);
    return 1 + (left_h > right_h ? left_h : right_h);
}

int bicolor_get_height(const Bicolor *tree) {
    return tree ? get_height_rec(tree->root) : -1;
}

// GET MAXIMUM (returns -1 if tree is empty)
int bicolor_get_max(const Bicolor *tree) {
    if (!tree || !tree->root) {
        return -1;
    }

    const Node *n = tree->root;
    while (n->right) {
        n = n->right;
    }

    return n->data;
}

// RANDOM TREE (Adds 30 distinct values in [0, 99] using time(NULL))
int bicolor_random_tree(Bicolor *tree) {
    if (!tree) {
        return 0;
    }

    int available[100];
    int count = 0;

    for (int value = 0; value < 100; value++) {
        if (!bicolor_search_it(tree, value)) {
            available[count++] = value;
        }
    }

    if (count < 30) {
        printf("Not enough unused values in [0, 99] to add 30 nodes.\n");
        return 0;
    }

    srand((unsigned int)time(NULL));
    for (int i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = available[i];
        available[i] = available[j];
        available[j] = tmp;
    }

    for (int i = 0; i < 30; i++) {
        if (!bicolor_insert(tree, available[i])) {
            return 0;
        }
    }

    return 1;
}

int main(void) {
    Bicolor bicolor;
    bicolor_init(&bicolor);

    if (!bicolor_random_tree(&bicolor)) {
        bicolor_destroy(&bicolor);
        return 1;
    }

    printf("In-order: ");
    bicolor_in_order(&bicolor);
    printf("\n");

    printf("Pre-order: ");
    bicolor_pre_order(&bicolor);
    printf("\n");

    printf("Post-order: ");
    bicolor_post_order(&bicolor);
    printf("\n");

    printf("Altura: %d\n", bicolor_get_height(&bicolor));

    int max_val = bicolor_get_max(&bicolor);
    printf("Máximo: %d\n", max_val);

    printf("Contém 42? %s\n", bicolor_search_it(&bicolor, 42) ? "true" : "false");
    printf("Contém 999? %s\n", bicolor_search_it(&bicolor, 999) ? "true" : "false");

    printf("Tentando inserir duplicata (%d)...\n", max_val);
    if (!bicolor_insert(&bicolor, max_val)) {
        printf("Duplicate element!\n");
    }

    printf("Removendo %d...\n", max_val);
    if (bicolor_delete(&bicolor, max_val)) {
        printf("Removido. Novo máximo: %d\n", bicolor_get_max(&bicolor));
    }

    bicolor_destroy(&bicolor);
    return 0;
}
