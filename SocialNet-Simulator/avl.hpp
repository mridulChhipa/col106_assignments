#ifndef AVL_HPP
#define AVL_HPP

#include <algorithm>
#include <functional>
#include <vector>

template <typename Key, typename Compare = std::less<Key>>
class AVLTree
{
    struct Node
    {
        Key key;
        Node *left;
        Node *right;
        int height;
        
    explicit Node(const Key &k) : key(k), left(nullptr), right(nullptr), height(1) {}
    explicit Node(Key &&k) : key(k), left(nullptr), right(nullptr), height(1) {}
    };

    Node *root;
    Compare cmp;

    int height(Node *N)
    {
        return N ? N->height : 0;
    }

    int get_balance(Node *N)
    {
        return N ? height(N->left) - height(N->right) : 0;
    }

    Node *right_rotate(Node *y)
    {
        Node *x = y->left;
        Node *T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = std::max(height(y->left), height(y->right)) + 1;
        x->height = std::max(height(x->left), height(x->right)) + 1;
        
        return x;
    }

    Node *left_rotate(Node *x)
    {
        Node *y = x->right;
        Node *T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = std::max(height(x->left), height(x->right)) + 1;
        y->height = std::max(height(y->left), height(y->right)) + 1;

        return y;
    }

    Node *insert(Node *node, const Key &key)
    {
        if (!node)
            return new Node(key);
        if (cmp(key, node->key))
            node->left = insert(node->left, key);
        else if (cmp(node->key, key))
            node->right = insert(node->right, key);
        else
            return node; // Duplicate keys not allowed

        node->height = 1 + std::max(height(node->left), height(node->right));
        int balance = get_balance(node);
        if (balance > 1 && cmp(key, node->left->key))
            return right_rotate(node);
        if (balance < -1 && cmp(node->right->key, key))
            return left_rotate(node);
        if (balance > 1 && cmp(node->left->key, key))
        {
            node->left = left_rotate(node->left);
            return right_rotate(node);
        }
        if (balance < -1 && cmp(key, node->right->key))
        {
            node->right = right_rotate(node->right);
            return left_rotate(node);
        }
        return node;
    }

    Node *insert(Node *node, Key &&key)
    {
        if (!node)
            return new Node(key);
        if (cmp(key, node->key))
            node->left = insert(node->left, key);
        else if (cmp(node->key, key))
            node->right = insert(node->right, key);
        else
            return node;

        node->height = 1 + std::max(height(node->left), height(node->right));

        int balance = get_balance(node);
        if (balance > 1 && cmp(key, node->left->key))
            return right_rotate(node);
        if (balance < -1 && cmp(node->right->key, key))
            return left_rotate(node);
        if (balance > 1 && cmp(node->left->key, key))
        {
            node->left = left_rotate(node->left);
            return right_rotate(node);
        }
        if (balance < -1 && cmp(key, node->right->key))
        {
            node->right = right_rotate(node->right);
            return left_rotate(node);
        }

        return node;
    }

    // helper to recursively delete nodes
    void clear(Node *node)
    {
        if (!node)
            return;

        clear(node->left);
        clear(node->right);
        delete node;
    }

    // private search that takes Node*
    bool equals(const Key &lhs, const Key &rhs) const
    {
        return !cmp(lhs, rhs) && !cmp(rhs, lhs);
    }

    bool search_node(Node *node, const Key &key) const
    {
        if (!node)
            return false;
        if (equals(key, node->key))
            return true;
        if (cmp(key, node->key))
            return search_node(node->left, key);
        return search_node(node->right, key);
    }

    void inorder_traversal(Node* node, std::vector<Key>& out) const
    {
        if (!node) return;
        inorder_traversal(node->left, out);
        out.push_back(node->key);
        inorder_traversal(node->right, out);
    }

public:
    AVLTree() : root(nullptr), cmp(Compare()) {}
    explicit AVLTree(Compare comparator) : root(nullptr), cmp(comparator) {}
    ~AVLTree()
    {
        clear(root);
        root = nullptr;
    }

    void insert(const Key &key)
    {
        root = insert(root, key);
    }

    void insert(Key &&key)
    {
        root = insert(root, key);
    }

    bool search(const Key &key) const
    {
        return search_node(root, key);
    }

    std::vector<Key> inorder() const
    {
        std::vector<Key> out;
        inorder_traversal(root, out);
        return out;
    }
};

#endif