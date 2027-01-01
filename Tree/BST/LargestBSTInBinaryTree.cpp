#include <iostream>
#include <utility>
using namespace std;
class Node
{
public:
    Node *left;
    Node *right;
    int val;
    Node(int data) : left(NULL), right(NULL), val(data) {}
};
Node *buildTree(Node *root)
{
    int data;
    cout << "Enter data ";
    cin >> data;
    if (data == -1)
        return NULL;

    root = new Node(data);
    cout << "For left node of " << root -> val << endl ;
    root->left = buildTree(root->left);
      cout << "For rightt node of " << root -> val << endl ;
    root->right = buildTree(root->right);

    return root;
}
// traversel
void inorderTraversel(Node* root){
    if(!root)
    return ;
    inorderTraversel(root -> left) ;
    cout << root -> val<< " " ;
    inorderTraversel(root -> right) ;
}

pair<bool,int> validBST(Node* root , int min,int max){
    if(!root)
     return {true,0} ;
    // for a node 
    if(root -> val > min && root->val  < max){
        pair<bool,int> left = validBST(root->left , min,root->val) ;
        pair<bool,int> right = validBST(root->right ,root->val , max) ;
        if(left.first && right.first)
          return make_pair(true,left.second+right.second+1) ;
        return make_pair(false ,left.second+right.second+1) ;
    }
    return {false,0} ;
}
void  largestBST(Node* root ,int &maxi){
    if(!root)
     return ;
    pair<bool,int> BSTCheck = validBST(root,INT_MIN ,INT_MAX) ;
    if(BSTCheck.first){
        maxi = max(maxi,BSTCheck.second) ;
    }
    largestBST(root ->left ,maxi);
    largestBST(root->right,maxi);

}
int main()
{
    Node *root = NULL;
    root = buildTree(root);
    
    int max_size = 0 ;
    largestBST(root , max_size) ;
    cout << "Largest BST size in Bin. Tree is " <<  max_size << endl ;
    return 0;
}