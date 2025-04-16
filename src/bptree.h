
class BPlusTreeNode {
    public:
        bool isLeaf;
        vector<int> keys;
        vector<BPlusTreeNode*> child; // for internal nodes
        vector<vector<int>> values;           // for leaf nodes
        BPlusTreeNode* next;             // leaf-level linkage
    
        BPlusTreeNode(bool leaf) {
            isLeaf = leaf;
            next = nullptr;
        }
    };
    
class BPlusTree{
    BPlusTreeNode* root;
    int maxkeys;
public:
    BPlusTree(int _t) {
        maxkeys = _t;
        root = new BPlusTreeNode(true);
    }
    void insertkey(int key,vector<int>& value);
    void deletekey(int key);
    vector<int> searchkey(int key);
    void printtree();
    BPlusTreeNode* findleaf(int key);
    void deleteKey(int key);
    void printTree();
private:
    void _insertInternal(int key, BPlusTreeNode* parent, BPlusTreeNode* child);
    void _deleteFromLeaf(BPlusTreeNode* leaf, int key);
};  