#ifndef BST_H
#define BST_H
#include "FurnitureRequest.h"
<<<<<<< HEAD

// MEMBER 5: Implement this entire class in this file only.
// BST indexes pointers owned by LinkedList. BST must NOT delete request records.
class BST {
private:
    struct Node {
        FurnitureRequest* data;
        Node* left;
        Node* right;
        explicit Node(FurnitureRequest* request)
            : data(request), left(nullptr), right(nullptr) {}
    };

    Node* root;

    Node* insertNode(Node* node, FurnitureRequest* request);
    Node* removeNode(Node* node, int requestId);
    Node* searchNode(Node* node, int requestId) const;
    Node* findMinNode(Node* node) const;
    Node* findMaxNode(Node* node) const;
    void inorderTraversal(Node* node) const;
    void preorderTraversal(Node* node) const;
    void postorderTraversal(Node* node) const;
    void destroyTree(Node* node);

public:
    BST();
    ~BST();

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    bool insert(FurnitureRequest* request);
    FurnitureRequest* search(int requestId) const;
    bool remove(int requestId);
    void inorder() const;
    void preorder() const;
    void postorder() const;
    FurnitureRequest* findMin() const;
    FurnitureRequest* findMax() const;
    bool isEmpty() const;
};

// Add all BST method implementations below, in this same file.

=======
#include <iostream>
class BST {struct Node{FurnitureRequest*data;Node*left;Node*right;Node(FurnitureRequest*p):data(p),left(nullptr),right(nullptr){}};Node*root;
 Node*insertNode(Node*n,FurnitureRequest*p){if(!n)return new(std::nothrow)Node(p);if(p->requestId<n->data->requestId)n->left=insertNode(n->left,p);else if(p->requestId>n->data->requestId)n->right=insertNode(n->right,p);return n;}
 Node*searchNode(Node*n,int id)const{while(n){if(id==n->data->requestId)return n;n=id<n->data->requestId?n->left:n->right;}return nullptr;}
 Node*minNode(Node*n)const{if(!n)return nullptr;while(n->left)n=n->left;return n;}
 Node*removeNode(Node*n,int id){if(!n)return nullptr;if(id<n->data->requestId)n->left=removeNode(n->left,id);else if(id>n->data->requestId)n->right=removeNode(n->right,id);else{if(!n->left){Node*r=n->right;delete n;return r;}if(!n->right){Node*l=n->left;delete n;return l;}Node*s=minNode(n->right);n->data=s->data;n->right=removeNode(n->right,s->data->requestId);}return n;}
 void walk(Node*n,int order)const{if(!n)return;if(order==1)std::cout<<n->data->requestId<<' ';walk(n->left,order);if(order==0)std::cout<<n->data->requestId<<' ';walk(n->right,order);if(order==2)std::cout<<n->data->requestId<<' ';}
 void destroy(Node*n){if(n){destroy(n->left);destroy(n->right);delete n;}}
public:BST():root(nullptr){}~BST(){destroy(root);}BST(const BST&)=delete;BST&operator=(const BST&)=delete;
 bool insert(FurnitureRequest*p){if(!p||search(p->requestId))return false;Node*n=insertNode(root,p);if(!root)root=n;return n!=nullptr;}
 FurnitureRequest*search(int id)const{Node*n=searchNode(root,id);return n?n->data:nullptr;}
 bool remove(int id){if(!search(id))return false;root=removeNode(root,id);return true;}
 void inorder()const{walk(root,0);std::cout<<'\n';}void preorder()const{walk(root,1);std::cout<<'\n';}void postorder()const{walk(root,2);std::cout<<'\n';}
 FurnitureRequest*findMin()const{Node*n=minNode(root);return n?n->data:nullptr;}FurnitureRequest*findMax()const{Node*n=root;if(!n)return nullptr;while(n->right)n=n->right;return n->data;}bool isEmpty()const{return !root;}
};
>>>>>>> origin/main
#endif
