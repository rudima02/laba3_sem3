#pragma once

#include <string>
#include <queue>
#include <vector>
#include <fstream>
#include <iostream>

struct FbTreeNode
{
    FbTreeNode *right;
    FbTreeNode *left;
    int key;
    bool isDummy; 

    FbTreeNode(int key, bool isDummy = false);
};

class FbTree
{
public:
    FbTreeNode *root;

    FbTree();
    FbTree(const std::string &file, bool binary);  
    ~FbTree();

    void add(int key);
    
    void remove(int key);
    
    FbTreeNode* search(int key);
    
    bool isFull() const;
    
    void DFSin(std::string &vec);
    void DFSpre(std::string &vec);
    void DFSpost(std::string &vec);
    void BFS(std::string &vec);
    
    std::string print();
    
    void writeToFile(const std::string &file);
    void writeToFileBinary(const std::string &file);
    
private:
    void destruct();
    void deleteTreeRec(FbTreeNode *node);
    
    FbTreeNode* findParentForInsert();
    FbTreeNode* findNodeToRemove();
    int countNodes(FbTreeNode* node) const;
    int getHeight(FbTreeNode* node) const;
    bool isPerfect(FbTreeNode* node, int height, int level = 0) const;
    
    void DFSinRec(std::string &vec, FbTreeNode *node);
    void DFSpreRec(std::string &vec, FbTreeNode *node);
    void DFSpostRec(std::string &vec, FbTreeNode *node);
    
    int readTreeNode(std::ifstream &ifs, FbTreeNode *&node);
    int readTreeNodeBinary(std::ifstream &ifs, FbTreeNode *&node);
};

bool isNumber(const std::string &s);