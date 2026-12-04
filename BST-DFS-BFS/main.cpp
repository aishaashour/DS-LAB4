#include <iostream>
#include <queue>

using namespace std;
/*
Lab 4 Tree
1. Write a function that takes the root of a binary tree and returns its Maximum Depth / Height,
    measured by the number of nodes along the longest path.
            1.a.  Approach 1 (Recursive - DFS): Using recursion to explore subtrees.
            1.b. Approach 2 (Iterative - BFS): Using a Queue to traverse the tree level by level without recursion.
*/


class Node
{
public :
    int data;
    Node* right;
    Node* left;

    Node(int data ){
        this->data=data;
        right=NULL;
        left=NULL;

    }
};

class BST
{
    Node* root; /// Start Point
public:
    BST()
    {
        root = NULL;
    }

    /// post order traversal (Left, Right, Root) in deletion
    void deleteTree(Node* node)
    {
        if(node != NULL)
        {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }
    ~BST()
    {
        deleteTree(root);
        root = NULL;
    }
    void add(int data)
    {
        Node* newNode = new Node(data);

        if(root == NULL)
        {
            root = newNode;
        }
        else
        {
            Node* current = root;
            Node* parent = NULL;
            while ( current != NULL)
            {
                parent = current;
                if(data > current->data)
                {
                    current = current->right;
                }
                else
                {
                    current = current->left;
                }
            }
            if(data > parent->data)
            {
                parent->right = newNode;
            }
            else
            {
                parent->left = newNode;
            }
        }
    }

    Node* getNodeByData(int data)
    {
        Node* current = root;
        while( current != NULL)
        {
            if(data == current->data)
            {
                return current;
            }
            else if(data > current->data)
            {
                current = current->right;
            }
            else
            {
                current = current->left;
            }
        }
        return NULL;
    }

    Node* getParentNode(int data)
    {
        Node* child = getNodeByData(data);
        if(child == root)
        {
            return NULL;
        }
        if(child != NULL)
        {
            Node* parent = root;
            while(parent != NULL)
            {
                if(parent->left == child || parent->right == child)
                {
                    return parent;
                }
                else
                {
                    if(data > parent->data)
                    {
                        parent = parent->right;
                    }
                    else
                    {
                        parent = parent->left;
                    }
                }
            }
        }
        return NULL;
    }

    Node* getMaxRight(Node* node)
    {
        if(node == NULL)
        {
            return NULL;
        }
        else
        {
            while(node->right != NULL)
            {
                node = node->right;
            }
        }
        return node;
    }

    void removeNode(int data)
    {
        Node* node = getNodeByData(data);

        if(node == NULL)
            return;

        Node* parent = getParentNode(data);
        Node* child = NULL;

        /// No children
        if(node->left == NULL && node->right == NULL)
        {
            if(node == root)
                root = NULL;
            else if(parent->left == node)
                parent->left = NULL;
            else
                parent->right = NULL;

            delete node;
        }

        /// One child
        else if(node->left == NULL || node->right == NULL)
        {
            if(node->left != NULL)
                child = node->left;
            else
                child = node->right;

            if(node == root)
                root = child;
            else if(parent->left == node)
                parent->left = child;
            else
                parent->right = child;

            delete node;
        }

        /// Two children
        else
        {
            Node* maxRight = getMaxRight(node->left);

            int temp = maxRight->data;
            removeNode(maxRight->data);
            node->data = temp;
        }
    }

    /// Inorder traversal (Left, Root, Right) to be printed sorted
    void displayInorder(Node* node)
    {
        if(node != NULL)
        {
            displayInorder(node->left);
            cout << node->data << " ";
            displayInorder(node->right);
        }
    }

    void display()
    {
        displayInorder(root);
        cout<<'\n';
    }

    /// DFS //////// return hight of the tree (as height is how many edges from root to farthest leaf)
    int getHeightRecursive(Node* node)
    {
        if(node == NULL)
        {
            return 0;
        }

        int leftHeight = getHeightRecursive(node->left);
        int rightHeight = getHeightRecursive(node->right);

        if(leftHeight > rightHeight)
        {
            return leftHeight + 1;
        }
        else
        {
            return rightHeight + 1;
        }
    }

    int getHeightDFS()
    {
        return getHeightRecursive(root) - 1; /// (-1) because the height is the number of edges
    }


    /// BFS //// also return height
    int getHeightBFS()
    {
        if(root == NULL)
            return -1;

        queue<Node*> q;
        q.push(root);

        int height = -1;

        while(!q.empty())
        {
            int levelSize = q.size();
            height++;

            for(int i = 0; i < levelSize; i++)
            {
                Node* current = q.front();
                q.pop();

                if(current->left != NULL)
                {
                    q.push(current->left);
                }
                if(current->right != NULL)
                {
                    q.push(current->right);
                }
            }
        }

        return height;
    }
};
int main()
{
    BST tree;

    tree.add(50);
    tree.add(30);
    tree.add(70);
    tree.add(20);
    tree.add(40);
    tree.add(60);
    tree.add(80);

    tree.display();

    tree.removeNode(50);
    tree.display();

    Node* found = tree.getNodeByData(30);

    (found != NULL)? cout << "\nNode Founded\n": cout << "\nNode not founded\n";

    cout << "\nHeight using DFS: "<< tree.getHeightDFS() << '\n';
    cout << "Height using BFS: "<< tree.getHeightBFS() << '\n';

    return 0;
}
