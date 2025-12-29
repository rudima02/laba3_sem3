#include "fbt.hpp"

using namespace std;

FbTreeNode::FbTreeNode(int key, bool isDummy) : 
    right(nullptr), left(nullptr), key(key), isDummy(isDummy) {}

FbTree::FbTree() : root(nullptr) {}

FbTree::FbTree(const string &file, bool binary) : root(nullptr)
{
    if(binary)
    {
        ifstream ifs(file, ifstream::binary);
        if(!ifs.is_open())
        {
            throw ios_base::failure("cant open file");
        }

        FbTreeNode *node = nullptr;
        queue<FbTreeNode*> q;
        switch(readTreeNodeBinary(ifs, node))
        {
            case 0:
                this->root = node;
                q.push(node);
                break;
            case 2:
                destruct();
                throw ios_base::failure("bad file");
                break;
        }
        while(!q.empty())
        {
            node = q.front();
            q.pop();
            if(!node->isDummy)
            {
                FbTreeNode *l;
                FbTreeNode *r;
                if(readTreeNodeBinary(ifs, l) || readTreeNodeBinary(ifs, r))
                {
                    destruct();
                    throw ios_base::failure("bad file");
                }
                node->right = r;
                node->left = l;
                if(!l->isDummy)
                {
                    q.push(l);
                }
                if(!r->isDummy)
                {
                    q.push(r);
                }
            }
        }

        ifs.close();
    }
    else
    {
        ifstream ifs(file);
        if(!ifs.is_open())
        {
            throw ios_base::failure("cant open file");
        }

        FbTreeNode *node = nullptr;
        queue<FbTreeNode*> q;
        switch(readTreeNode(ifs, node))
        {
            case 0:
                this->root = node;
                q.push(node);
                break;
            case 2:
                destruct();
                throw ios_base::failure("bad file");
                break;
        }
        while(!q.empty())
        {
            node = q.front();
            q.pop();
            if(!node->isDummy)
            {
                FbTreeNode *l;
                FbTreeNode *r;
                if(readTreeNode(ifs, l) || readTreeNode(ifs, r))
                {
                    destruct();
                    throw ios_base::failure("bad file");
                }
                node->right = r;
                node->left = l;
                if(!l->isDummy)
                {
                    q.push(l);
                }
                if(!r->isDummy)
                {
                    q.push(r);
                }
            }
        }
        ifs.close();
    }
}

void FbTree::deleteTreeRec(FbTreeNode *node)
{
    if(node == nullptr || node->isDummy)
        return;
        
    deleteTreeRec(node->left);
    deleteTreeRec(node->right);
    
    if(node->left && node->left->isDummy)
    {
        delete node->left;
        node->left = nullptr;
    }
    if(node->right && node->right->isDummy)
    {
        delete node->right;
        node->right = nullptr;
    }
    
    delete node;
}

void FbTree::destruct()
{
    deleteTreeRec(this->root);
    this->root = nullptr;
}

FbTree::~FbTree()
{
    destruct();   
}

int FbTree::countNodes(FbTreeNode* node) const
{
    if(node == nullptr || node->isDummy)
        return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

int FbTree::getHeight(FbTreeNode* node) const
{
    if(node == nullptr || node->isDummy)
        return 0;
    return 1 + max(getHeight(node->left), getHeight(node->right));
}

bool FbTree::isPerfect(FbTreeNode* node, int height, int level) const
{
    if(node == nullptr || node->isDummy)
        return true;
    
    if(node->left == nullptr && node->right == nullptr)
        return (height == level + 1);
        
    if(node->left == nullptr || node->right == nullptr)
        return false;
        
    return isPerfect(node->left, height, level + 1) && 
           isPerfect(node->right, height, level + 1);
}

bool FbTree::isFull() const
{
    if(root == nullptr)
        return true;
        
    int height = getHeight(root);
    return isPerfect(root, height);
}

FbTreeNode* FbTree::findParentForInsert()
{
    if(root == nullptr)
        return nullptr;
        
    queue<FbTreeNode*> q;
    q.push(root);
    
    while(!q.empty())
    {
        FbTreeNode* current = q.front();
        q.pop();
        
        cout << "DEBUG findParentForInsert: проверяем узел " << current->key 
             << ", left = " << current->left 
             << ", right = " << current->right << endl;
        
        if(current->left == nullptr || 
           (current->left && current->left->isDummy))
        {
            cout << "DEBUG findParentForInsert: подходит для левого потомка" << endl;
            return current;
        }
        
        if(current->right == nullptr || 
           (current->right && current->right->isDummy))
        {
            cout << "DEBUG findParentForInsert: подходит для правого потомка" << endl;
            return current;
        }
        
        if(current->left && !current->left->isDummy)
        {
            q.push(current->left);
            cout << "DEBUG findParentForInsert: добавляем левого потомка в очередь" << endl;
        }
        if(current->right && !current->right->isDummy)
        {
            q.push(current->right);
            cout << "DEBUG findParentForInsert: добавляем правого потомка в очередь" << endl;
        }
    }
    
    cout << "DEBUG findParentForInsert: не найден подходящий родитель" << endl;
    return nullptr;
}

void FbTree::add(int key)
{
    cout << "DEBUG add: добавляем ключ " << key << endl;
    
    FbTreeNode* newNode = new FbTreeNode(key);
    cout << "DEBUG add: создан новый узел " << newNode << endl;
    
    if(root == nullptr)
    {
        cout << "DEBUG add: устанавливаем как корень" << endl;
        root = newNode;
        
        root->left = new FbTreeNode(0, true);
        root->right = new FbTreeNode(0, true);
        cout << "DEBUG add: созданы dummy-узлы" << endl;
        return;
    }
    
    cout << "DEBUG add: ищем родителя для вставки" << endl;
    FbTreeNode* parent = findParentForInsert();
    
    if(parent == nullptr)
    {
        cout << "DEBUG add: ERROR - не найден родитель для вставки!" << endl;
        cout << "DEBUG add: создаем новый корень и перестраиваем дерево" << endl;
        
        FbTreeNode* oldRoot = root;
        root = newNode;
        root->left = oldRoot;
        root->right = new FbTreeNode(0, true);
        
        if(root->left == nullptr)
            root->left = new FbTreeNode(0, true);
        if(root->right == nullptr)
            root->right = new FbTreeNode(0, true);
            
        cout << "DEBUG add: дерево перестроено" << endl;
        return;
    }
    
    cout << "DEBUG add: найден родитель: key=" << parent->key 
         << ", isDummy=" << parent->isDummy << endl;
    
    if(parent->left == nullptr || 
       (parent->left && parent->left->isDummy))
    {
        cout << "DEBUG add: вставляем как левого потомка" << endl;
        if(parent->left && parent->left->isDummy) {
            delete parent->left;
        }
        parent->left = newNode;
    }
    else if(parent->right == nullptr || 
            (parent->right && parent->right->isDummy))
    {
        cout << "DEBUG add: вставляем как правого потомка" << endl;
        if(parent->right && parent->right->isDummy) {
            delete parent->right;
        }
        parent->right = newNode;
    }
    else
    {
        cout << "DEBUG add: ERROR - оба потомка заняты!" << endl;
        delete newNode;
        return;
    }
    
    cout << "DEBUG add: добавляем dummy-узлы к новому узлу" << endl;
    if(newNode->left == nullptr)
        newNode->left = new FbTreeNode(0, true);
    if(newNode->right == nullptr)
        newNode->right = new FbTreeNode(0, true);
    
    cout << "DEBUG add: добавление завершено успешно" << endl;
}

FbTreeNode* FbTree::findNodeToRemove()
{
    if(root == nullptr)
        return nullptr;
        
    queue<FbTreeNode*> q;
    q.push(root);
    FbTreeNode* lastNode = nullptr;
    
    while(!q.empty())
    {
        FbTreeNode* current = q.front();
        q.pop();
        
        if(!current->isDummy)
        {
            lastNode = current;
        }
        
        if(current->left != nullptr && !current->left->isDummy)
            q.push(current->left);
        if(current->right != nullptr && !current->right->isDummy)
            q.push(current->right);
    }
    
    return lastNode;
}

void FbTree::remove(int key)
{
    FbTreeNode* nodeToDelete = search(key);
    if(nodeToDelete == nullptr || nodeToDelete->isDummy)
        return;
        
    FbTreeNode* deepestNode = findNodeToRemove();
    
    if(deepestNode == nullptr || deepestNode == nodeToDelete)
    {
        delete nodeToDelete;
        root = nullptr;
        return;
    }
    
    nodeToDelete->key = deepestNode->key;
    
    FbTreeNode* parent = nullptr;
    queue<FbTreeNode*> q;
    q.push(root);
    
    while(!q.empty())
    {
        FbTreeNode* current = q.front();
        q.pop();
        
        if(current->left == deepestNode)
        {
            parent = current;
            break;
        }
        if(current->right == deepestNode)
        {
            parent = current;
            break;
        }
        
        if(current->left != nullptr && !current->left->isDummy)
            q.push(current->left);
        if(current->right != nullptr && !current->right->isDummy)
            q.push(current->right);
    }
    
    if(parent != nullptr)
    {
        if(parent->left == deepestNode)
        {
            delete deepestNode;
            parent->left = new FbTreeNode(0, true);
        }
        else if(parent->right == deepestNode)
        {
            delete deepestNode;
            parent->right = new FbTreeNode(0, true);
        }
    }
}

FbTreeNode *FbTree::search(int key)
{
    if(root == nullptr)
        return nullptr;
        
    queue<FbTreeNode*> q;
    q.push(root);
    
    while(!q.empty())
    {
        FbTreeNode* node = q.front();
        q.pop();
        
        if(!node->isDummy && node->key == key)
            return node;
            
        if(node->left != nullptr && !node->left->isDummy)
            q.push(node->left);
        if(node->right != nullptr && !node->right->isDummy)
            q.push(node->right);
    }
    
    return nullptr;
}

void FbTree::DFSinRec(string &vec, FbTreeNode *node)
{
    if(node == nullptr || node->isDummy)
        return;

    DFSinRec(vec, node->left);
    if(!node->isDummy)
    {
        vec += to_string(node->key) + " ";
    }
    DFSinRec(vec, node->right);
}

void FbTree::DFSpreRec(string &vec, FbTreeNode *node)
{
    if(node == nullptr || node->isDummy)
        return;

    if(!node->isDummy)
    {
        vec += to_string(node->key) + " ";
    }
    DFSpreRec(vec, node->left);
    DFSpreRec(vec, node->right);
}

void FbTree::DFSpostRec(string &vec, FbTreeNode *node)
{
    if(node == nullptr || node->isDummy)
        return;

    DFSpostRec(vec, node->left);
    DFSpostRec(vec, node->right);
    if(!node->isDummy)
    {
        vec += to_string(node->key) + " ";
    }
}

void FbTree::DFSin(string &vec)
{
    vec.clear();
    if(this->root == nullptr)
        return;

    DFSinRec(vec, this->root);
}

void FbTree::DFSpre(string &vec)
{
    vec.clear();
    if(this->root == nullptr)
        return;

    DFSpreRec(vec, this->root);
}

void FbTree::DFSpost(string &vec)
{
    vec.clear();
    if(this->root == nullptr)
        return;

    DFSpostRec(vec, this->root);
}

void FbTree::BFS(string &vec)
{
    vec.clear();
    if(this->root == nullptr)
        return;
    
    queue<FbTreeNode*> q;
    q.push(this->root);
    
    while (!q.empty())
    {
        FbTreeNode* node = q.front();
        q.pop();
        
        if(!node->isDummy)
        {
            vec += to_string(node->key) + " ";
        }
        
        if(node->left != nullptr && !node->left->isDummy)
        {
            q.push(node->left);
        }
        if(node->right != nullptr && !node->right->isDummy)
        {
            q.push(node->right);
        }
    }
}

string FbTree::print()
{
    if(this->root == nullptr)
    {
        return "Empty tree\n";
    }
    
    string a = "";
    string order = "";

    a += "Full Binary Tree (";
    a += isFull() ? "is full)\n" : "is not full)\n";
    
    BFS(order);
    a += "BFS: " + order + "\n";

    DFSin(order);
    a += "DFS in order: " + order + "\n";

    DFSpost(order);
    a += "DFS post order: " + order + "\n";

    DFSpre(order);
    a += "DFS pre order: " + order + "\n";
    
    a += "Total nodes: " + to_string(countNodes(root)) + "\n";
    a += "Height: " + to_string(getHeight(root)) + "\n";
    
    return a;
}

bool isNumber(const string &s)  
{
    if(s.empty()) return false;
    
    if(!(s[0] == '-' || (s[0] >= '0' && s[0] <= '9')))
    {
        return false;
    }

    for(size_t i = 1; i < s.size(); i++)
    {
        if(s[i] < '0' || s[i] > '9')
        {
            return false;
        }
    }
    return true;
}

int FbTree::readTreeNode(ifstream &ifs, FbTreeNode *&node)
{
    string a;
    if(ifs >> a)
    {
        if(a == "00")
        {
            node = new FbTreeNode(0, true);
        }
        else if(isNumber(a))
        {
            node = new FbTreeNode(stoi(a), false);
        }
        else
        {
            return 2; 
        }
    }
    else
    {
        return 1; 
    }
    return 0;
}

void FbTree::writeToFile(const string &file)
{    
    cout << "DEBUG writeToFile: начат, файл = " << file << endl;
    cout << "DEBUG writeToFile: root = " << root << endl;
    
    ofstream ofs(file);
    if(!ofs.is_open())
    {
        cout << "DEBUG writeToFile: ошибка открытия файла" << endl;
        throw ios_base::failure("cant open file");
    }
    
    cout << "DEBUG writeToFile: файл открыт успешно" << endl;
    
    if(root == nullptr)
    {
        cout << "DEBUG writeToFile: дерево пустое" << endl;
        ofs.close();
        return;
    }
    
    cout << "DEBUG writeToFile: начинаем запись, root->key = " << root->key << endl;
    
    queue<FbTreeNode*> q;
    q.push(this->root);
    
    while (!q.empty())
    {
        cout << "DEBUG writeToFile: размер очереди = " << q.size() << endl;
        FbTreeNode* node = q.front();
        q.pop();
        
        cout << "DEBUG writeToFile: обрабатываем узел: " << node 
             << ", key = " << node->key 
             << ", isDummy = " << node->isDummy << endl;
        
        if(node->isDummy)
        {
            cout << "DEBUG writeToFile: записываем 00" << endl;
            ofs << "00 ";
        }
        else
        {
            cout << "DEBUG writeToFile: записываем ключ " << node->key << endl;
            ofs << node->key << " ";
            
            cout << "DEBUG writeToFile: left = " << node->left << ", right = " << node->right << endl;
            
            if(node->left) {
                cout << "DEBUG writeToFile: добавляем левого потомка в очередь" << endl;
                q.push(node->left);
            } else {
                cout << "DEBUG writeToFile: левый потомок nullptr!" << endl;
            }
            
            if(node->right) {
                cout << "DEBUG writeToFile: добавляем правого потомка в очередь" << endl;
                q.push(node->right);
            } else {
                cout << "DEBUG writeToFile: правый потомок nullptr!" << endl;
            }
        }
    }
    
    cout << "DEBUG writeToFile: запись завершена" << endl;
    ofs.close();
}

int FbTree::readTreeNodeBinary(ifstream &ifs, FbTreeNode *&node)
{
    int key;
    char isDummy;
    
    if(ifs.read((char*)&key, sizeof(key)).gcount() == sizeof(key))
    {
        ifs.read((char*)&isDummy, sizeof(isDummy));
        
        if(isDummy != 0 && isDummy != 1)
        {
            return 2; 
        }
        
        node = new FbTreeNode(key, isDummy == 1);
    }
    else if(ifs.gcount() == 0)
    {
        return 1;
    }
    else
    {
        return 2;
    }
    
    return 0;
}

void FbTree::writeToFileBinary(const string &file)
{
    ofstream ofs(file, ofstream::binary);
    if(!ofs.is_open())
    {
        throw ios_base::failure("cant open file");
    }
    
    if(root == nullptr)
    {
        ofs.close();
        return;
    }
    
    queue<FbTreeNode*> q;
    q.push(this->root);
    
    while (!q.empty())
    {
        FbTreeNode* node = q.front();
        q.pop();
        
        ofs.write((char*)&node->key, sizeof(node->key));
        char dummy = node->isDummy ? 1 : 0;
        ofs.write(&dummy, sizeof(dummy));
        
        if(!node->isDummy)
        {
            q.push(node->left);
            q.push(node->right);
        }
    }
    
    ofs.close();
}