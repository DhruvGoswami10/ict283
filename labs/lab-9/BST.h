/**
 * @class BST
 * @brief Template Binary Search Tree using recursive operations.
 *
 * Stores values in sorted order. Left subtree values are less than
 * the node, right subtree values are greater. Duplicates are not
 * inserted. Implements Rule of 3 because heap memory is used for nodes.
 *
 * The stored type T must support operators <, >, == and operator<<.
 * Traversals print directly to std::cout using operator<<.
 *
 * @author Dhruv Goswami
 * @version 01
 * @date 13/03/2026
 */

#ifndef BST_H
#define BST_H

#include <iostream>

template <class T>
class BST
{
public:

        /**
         * @brief Default constructor
         *
         * Creates an empty tree.
         */
    BST();

        /**
         * @brief Destructor
         *
         * Frees all nodes in the tree.
         */
    ~BST();

        /**
         * @brief Copy constructor (Rule of 3)
         *
         * Deep copies another tree.
         *
         * @param other - the BST to copy from
         */
    BST(const BST<T>& other);

        /**
         * @brief Assignment operator (Rule of 3)
         *
         * Deep copies another tree into this one.
         *
         * @param other - the BST to copy from
         * @return BST<T>& - reference to this tree
         */
    BST<T>& operator=(const BST<T>& other);

        /**
         * @brief Inserts a value into the tree
         *
         * Maintains the BST invariant. Duplicates are ignored.
         *
         * @param value - the value to insert
         * @post BST invariant is maintained
         */
    void Insert(const T& value);

        /**
         * @brief Searches for a value in the tree
         *
         * @param value - the value to search for
         * @return true if the value is found, false otherwise
         */
    bool Search(const T& value) const;

        /**
         * @brief In-order traversal (left, root, right)
         *
         * Prints each value to std::cout using operator<<.
         * Visits nodes in sorted ascending order.
         */
    void InOrder() const;

        /**
         * @brief Pre-order traversal (root, left, right)
         *
         * Prints each value to std::cout using operator<<.
         */
    void PreOrder() const;

        /**
         * @brief Post-order traversal (left, right, root)
         *
         * Prints each value to std::cout using operator<<.
         */
    void PostOrder() const;

        /**
         * @brief Checks if the tree is empty
         *
         * @return true if empty, false otherwise
         */
    bool IsEmpty() const;

        /**
         * @brief Verifies the BST invariant holds for the entire tree
         *
         * For every node, all left subtree values must be less and
         * all right subtree values must be greater.
         *
         * @return true if the invariant holds, false otherwise
         */
    bool CheckInvariant() const;

private:

        /// @brief Node structure for the BST
    struct Node
    {
        T data;       ///< The stored value
        Node* left;   ///< Pointer to left child
        Node* right;  ///< Pointer to right child
    };

        /// Pointer to the root node
    Node* root;

        /**
         * @brief Recursive helper for Insert
         * @param node - reference to current node pointer
         * @param value - value to insert
         */
    void InsertRec(Node*& node, const T& value);

        /**
         * @brief Recursive helper for Search
         * @param node - current node pointer
         * @param value - value to find
         * @return true if found
         */
    bool SearchRec(Node* node, const T& value) const;

        /**
         * @brief Recursive helper for InOrder
         * @param node - current node pointer
         */
    void InOrderRec(Node* node) const;

        /**
         * @brief Recursive helper for PreOrder
         * @param node - current node pointer
         */
    void PreOrderRec(Node* node) const;

        /**
         * @brief Recursive helper for PostOrder
         * @param node - current node pointer
         */
    void PostOrderRec(Node* node) const;

        /**
         * @brief Recursively deletes all nodes
         *
         * Used by the destructor. Private because the client
         * should never manually delete the tree.
         *
         * @param node - current node to delete from
         */
    void DeleteTree(Node* node);

        /**
         * @brief Recursively deep copies a subtree
         * @param node - root of subtree to copy
         * @return pointer to the new subtree root
         */
    Node* CopyTree(Node* node) const;

        /**
         * @brief Recursive helper for CheckInvariant
         * @param node - current node
         * @param min - minimum allowed value (or nullptr if none)
         * @param max - maximum allowed value (or nullptr if none)
         * @return true if invariant holds in this subtree
         */
    bool CheckInvariantRec(Node* node, const T* min, const T* max) const;
};


// ---- Implementation ----

template <class T>
BST<T>::BST() : root(nullptr)
{
}

template <class T>
BST<T>::~BST()
{
    DeleteTree(root);
    root = nullptr;
}

template <class T>
BST<T>::BST(const BST<T>& other) : root(CopyTree(other.root))
{
}

template <class T>
BST<T>& BST<T>::operator=(const BST<T>& other)
{
    if (this != &other)
    {
        DeleteTree(root);
        root = CopyTree(other.root);
    }
    return *this;
}

// Insert: go left if less, right if greater, skip if equal (no duplicates)
template <class T>
void BST<T>::Insert(const T& value)
{
    InsertRec(root, value);
}

template <class T>
void BST<T>::InsertRec(Node*& node, const T& value)
{
    if (node == nullptr)
    {
        node = new Node;
        node->data = value;
        node->left = nullptr;
        node->right = nullptr;
    }
    else if (value < node->data)
    {
        InsertRec(node->left, value);
    }
    else if (value > node->data)
    {
        InsertRec(node->right, value);
    }
    // else value == node->data: duplicate ignored
}

// Search: go left if less, right if greater, found if equal
template <class T>
bool BST<T>::Search(const T& value) const
{
    return SearchRec(root, value);
}

template <class T>
bool BST<T>::SearchRec(Node* node, const T& value) const
{
    if (node == nullptr)
        return false;

    if (value == node->data)
        return true;
    else if (value < node->data)
        return SearchRec(node->left, value);
    else
        return SearchRec(node->right, value);
}

// InOrder: left, root, right - gives sorted output
template <class T>
void BST<T>::InOrder() const
{
    InOrderRec(root);
}

template <class T>
void BST<T>::InOrderRec(Node* node) const
{
    if (node != nullptr)
    {
        InOrderRec(node->left);
        std::cout << node->data << " ";
        InOrderRec(node->right);
    }
}

// PreOrder: root, left, right
template <class T>
void BST<T>::PreOrder() const
{
    PreOrderRec(root);
}

template <class T>
void BST<T>::PreOrderRec(Node* node) const
{
    if (node != nullptr)
    {
        std::cout << node->data << " ";
        PreOrderRec(node->left);
        PreOrderRec(node->right);
    }
}

// PostOrder: left, right, root
template <class T>
void BST<T>::PostOrder() const
{
    PostOrderRec(root);
}

template <class T>
void BST<T>::PostOrderRec(Node* node) const
{
    if (node != nullptr)
    {
        PostOrderRec(node->left);
        PostOrderRec(node->right);
        std::cout << node->data << " ";
    }
}

template <class T>
bool BST<T>::IsEmpty() const
{
    return root == nullptr;
}

// Delete all nodes recursively (post-order deletion)
template <class T>
void BST<T>::DeleteTree(Node* node)
{
    if (node != nullptr)
    {
        DeleteTree(node->left);
        DeleteTree(node->right);
        delete node;
    }
}

// Deep copy a subtree recursively (pre-order copy)
template <class T>
typename BST<T>::Node* BST<T>::CopyTree(Node* node) const
{
    if (node == nullptr)
        return nullptr;

    Node* newNode = new Node;
    newNode->data = node->data;
    newNode->left = CopyTree(node->left);
    newNode->right = CopyTree(node->right);
    return newNode;
}

// Check that every node satisfies min < node < max
template <class T>
bool BST<T>::CheckInvariant() const
{
    return CheckInvariantRec(root, nullptr, nullptr);
}

template <class T>
bool BST<T>::CheckInvariantRec(Node* node, const T* min, const T* max) const
{
    if (node == nullptr)
        return true;

    if (min != nullptr && !(node->data > *min))
        return false;

    if (max != nullptr && !(node->data < *max))
        return false;

    return CheckInvariantRec(node->left, min, &(node->data)) &&
           CheckInvariantRec(node->right, &(node->data), max);
}

#endif // BST_H
