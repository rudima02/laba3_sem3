#include "array.hpp"
#include "forwardlist.hpp"
#include "list.hpp"
#include "queue.hpp"
#include "stack.hpp"
#include "hashtabledouble.hpp"
#include "fbt.hpp"
#include <iostream>
#include <cstring>
#include <memory>

using namespace std;

unique_ptr<FbTree> loadFbTree(const string& file, bool binary = false)
{
    try {
        return make_unique<FbTree>(file, binary);
    } 
    catch(const ios_base::failure& e) {
        return make_unique<FbTree>();
    }
}


void printHelp()
{
    cout << "Usage: ./main [FILE] [COMMAND] [ARGUMENTS]\n";
}

int main(int argc, char* argv[])
{
    if(argc < 3)
    {
        printHelp();
        return 0;
    }

    string file(argv[1]);

    switch(argv[2][0])
    {
        case 'A'://array
        {
            Array *arr = new Array(file, false);
            if(strcmp(&argv[2][1], "ADD") == 0)
            {
                if(argc != 4)
                {
                    printHelp();
                    delete arr;
                    return 0;
                }
                arr->add(argv[3]);
                
                arr->writeToFile(file);
                
            }
            else if(strcmp(&argv[2][1], "INSERT") == 0)
            {
                if(argc != 5)
                {
                    printHelp();
                    delete arr;
                    return 0;
                }
                string indexstr = argv[4];
                if(!isNumber(indexstr))
                {
                    cout << "индекс - не число\n";
                    delete arr;
                    return 1;
                }
                arr->add(argv[3], stoi(indexstr));
                
                arr->writeToFile(file);
                
            }
            else if(strcmp(&argv[2][1], "GET") == 0)
            {
                if(argc != 4)
                {
                    printHelp();
                    delete arr;
                    return 0;
                }
                string indexstr = argv[3];
                if(!isNumber(indexstr))
                {
                    cout << "индекс - не число\n";
                    delete arr;
                    return 1;
                }
                cout << arr->get(stoi(indexstr)) << "\n";
            }
            else if(strcmp(&argv[2][1], "REMOVE") == 0)
            {
                if(argc != 4)
                {
                    printHelp();
                    delete arr;
                    return 0;
                }
                string indexstr = argv[3];
                if(!isNumber(indexstr))
                {
                    cout << "индекс - не число\n";
                    delete arr;
                    return 1;
                }
                arr->remove(stoi(indexstr));
                
                arr->writeToFile(file);
                
            }
            else if(strcmp(&argv[2][1], "CHANGE") == 0)
            {
                if(argc != 5)
                {
                    printHelp();
                    delete arr;
                    return 0;
                }
                string indexstr = argv[3];
                if(!isNumber(indexstr))
                {
                    cout << "индекс - не число\n";
                    delete arr;
                    return 1;
                }
                arr->change(stoi(indexstr), argv[4]);
                
                arr->writeToFile(file);
                
            }
            else if(strcmp(&argv[2][1], "SIZE") == 0)
            {
                if(argc != 3)
                {
                    printHelp();
                    delete arr;
                    return 0;
                }
                cout << arr->getSize() << "\n";
            }
            else if(strcmp(&argv[2][1], "PRINT") == 0)
            {
                if(argc != 3)
                {
                    printHelp();
                    delete arr;
                    return 0;
                }
                cout << arr->toString() << "\n";
            }
            else
            {
                cout << "Неизвестная операция\n";
                delete arr;
                return 1;
            }
            delete arr;
            break;
        }
        case 'F'://forward list
        {
            ForwardList *fl = new ForwardList(file, false);
            string command = &argv[2][1];
            
            if(command == "ADDTAIL")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete fl;
                    return 0;
                }
                fl->addTail(argv[3]);
                
                fl->writeToFile(file);
                
            }
            else if(command == "ADDHEAD")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete fl;
                    return 0;
                }
                fl->addHead(argv[3]);
                
                fl->writeToFile(file);
                
            }
            else if(command == "INSERT")
            {
                if(argc != 5)
                {
                    printHelp();
                    delete fl;
                    return 0;
                }
                string indexstr = argv[4];
                if(!isNumber(indexstr))
                {
                    cout << "индекс - не число\n";
                    delete fl;
                    return 1;
                }
                int index = stoi(indexstr);
                fl->insert(argv[3], index);
                
                fl->writeToFile(file);
                
            }
            else if(command == "REMOVETAIL")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete fl;
                    return 0;
                }
                fl->removeTail();
                
                fl->writeToFile(file);
                
            }
            else if(command == "REMOVEHEAD")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete fl;
                    return 0;
                }
                fl->removeHead();
                
                fl->writeToFile(file);
                
            }
            else if(command == "REMOVEINDEX")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete fl;
                    return 0;
                }
                string indexstr = argv[3];
                if(!isNumber(indexstr))
                {
                    cout << "Индекс - не число\n";
                    delete fl;
                    return 1;
                }
                int index = stoi(indexstr);
                fl->remove(index);
                
                fl->writeToFile(file);
                
            }
            else if(command == "PRINT")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete fl;
                    return 0;
                }
                cout << "С головы: " << fl->toStringFromHead() << "\n";
                cout << "С хвоста " << fl->toStringFromTail() << "\n";
            }
            else if(command == "REMOVE")
            {
                if(argc != 5)
                {
                    printHelp();
                    delete fl;
                    return 0;
                }
                string numstr = argv[4];
                if(!isNumber(numstr))
                {
                    cout << "Значение или номер вхождения - не число\n";
                    delete fl;
                    return 1;
                }
                fl->removeKey(argv[3], stoi(numstr));                
                
                fl->writeToFile(file);
                
            }
            else if(command == "FIND")
            {
                if(argc != 5)
                {
                    printHelp();
                    delete fl;
                    return 0;
                }
                string numstr = argv[4];
                if(!isNumber(numstr))
                {
                    cout << "Значение или номер вхождения - не число\n";
                    delete fl;
                    return 1;
                }
                auto node = fl->find(argv[3], stoi(numstr));                
                if(node != nullptr)
                    cout << "Найдено\n";
                else
                    cout << "Не найдено\n";
            }
            else
            {
                cout << "Неизвестная операция\n";
                delete fl;
                return 1;
            }
            delete fl;
            break;
        }
        case 'L'://list
        {
            List *list = new List(file, false);
            string command = &argv[2][1];
            
            if(command == "ADDTAIL")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete list;
                    return 0;
                }
                list->addTail(argv[3]);
                
                list->writeToFile(file);
                
            }
            else if(command == "ADDHEAD")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete list;
                    return 0;
                }
                list->addHead(argv[3]);
                
                list->writeToFile(file);
                
            }
            else if(command == "INSERT")
            {
                if(argc != 5)
                {
                    printHelp();
                    delete list;
                    return 0;
                }
                string indexstr = argv[4];
                if(!isNumber(indexstr))
                {
                    cout << "индекс - не число\n";
                    delete list;
                    return 1;
                }
                int index = stoi(indexstr);
                list->insert(argv[3], index);
                
                list->writeToFile(file);
                
            }
            else if(command == "REMOVETAIL")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete list;
                    return 0;
                }
                list->removeTail();
                
                list->writeToFile(file);
                
            }
            else if(command == "REMOVEHEAD")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete list;
                    return 0;
                }
                list->removeHead();
                
                list->writeToFile(file);
                
            }
            else if(command == "REMOVEINDEX")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete list;
                    return 0;
                }
                string indexstr = argv[3];
                if(!isNumber(indexstr))
                {
                    cout << "Индекс - не число\n";
                    delete list;
                    return 1;
                }
                int index = stoi(indexstr);
                list->remove(index);
                
                list->writeToFile(file);
                
            }
            else if(command == "PRINT")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete list;
                    return 0;
                }
                cout << "С головы: " << list->toStringFromHead() << "\n";
                cout << "С хвоста: " << list->toStringFromTail() << "\n";
            }
            else if(command == "REMOVE")
            {
                if(argc != 5)
                {
                    printHelp();
                    delete list;
                    return 0;
                }
                string numstr = argv[4];
                if(!isNumber(numstr))
                {
                    cout << "Номер вхождения - не число\n";
                    delete list;
                    return 1;
                }
                list->removeKey(argv[3], stoi(numstr));                
                
                list->writeToFile(file);
                
            }
            else if(command == "FIND")
            {
                if(argc != 5)
                {
                    printHelp();
                    delete list;
                    return 0;
                }
                string numstr = argv[4];
                if(!isNumber(numstr))
                {
                    cout << "Номер вхождения - не число\n";
                    delete list;
                    return 1;
                }
                auto node = list->find(argv[3], stoi(numstr));                
                if(node != nullptr)
                    cout << "Найдено\n";
                else
                    cout << "Не найдено\n";
            }
            else
            {
                cout << "Неизвестная операция\n";
                delete list;
                return 1;
            }
            delete list;
            break;
        }
        case 'Q'://queue
        {
            Queue *q = new Queue(file, false);
            string command = &argv[2][1];
            
            if(command == "PUSH")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete q;
                    return 0;
                }
                q->push(argv[3]);
                
                q->writeToFile(file);
                
            }
            else if(command == "POP")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete q;
                    return 0;
                }
                std::string a = q->pop();
                cout << a << "\n";
                
                q->writeToFile(file);
                
            }
            else if(command == "PRINT")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete q;
                    return 0;
                }
                cout << "С начала: " << q->toString() << "\n";
            }
            else
            {
                cout << "Неизвестная операция\n";
                delete q;
                return 1;
            }
            delete q;
            break;
        }
        case 'S'://stack
        {
            Stack *s = new Stack(file, false);
            string command = &argv[2][1];
            
            if(command == "PUSH")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete s;
                    return 0;
                }
                s->push(argv[3]);
                
                s->writeToFile(file);
                
            }
            else if(command == "POP")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete s;
                    return 0;
                }
                std::string a = s->pop();
                cout << a << "\n";
                
                s->writeToFile(file);
                
            }
            else if(command == "PRINT")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete s;
                    return 0;
                }
                cout << "С конца: " << s->toString() << "\n";
            }
            else
            {
                cout << "Неизвестная операция\n";
                delete s;
                return 1;
            }
            delete s;
            break;
        }
        case 'T': //fbt
        {
            auto t = loadFbTree(file, false);
            string command = &argv[2][1];
            
            if(command == "ADD")
            {
                if(argc != 4)
                {
                    cout << "Usage: ./main [FILE] TADD [KEY]\n";
                    return 1;
                }
                string keystr = argv[3];
                if(!isNumber(keystr))
                {
                    cout << "Key must be a number\n";
                    return 1;
                }
                
                int key = stoi(keystr);
                t->add(key);
                
                try {
                    t->writeToFile(file);
                    cout << "Element " << key << " added to tree and saved to " << file << "\n";
                } 
                catch(const exception& e) {
                    cout << "Error saving: " << e.what() << "\n";
                    return 1;
                }
            }
            else if(command == "REMOVE")
            {
                if(argc != 4)
                {
                    cout << "Usage: ./main [FILE] TREMOVE [KEY]\n";
                    return 1;
                }
                string keystr = argv[3];
                if(!isNumber(keystr))
                {
                    cout << "Key must be a number\n";
                    return 1;
                }
                
                int key = stoi(keystr);
                t->remove(key);
                
                try {
                    t->writeToFile(file);
                    cout << "Element " << key << " removed from tree and saved to " << file << "\n";
                } 
                catch(const exception& e) {
                    cout << "Error saving: " << e.what() << "\n";
                    return 1;
                }
            }
            else if(command == "FIND")
            {
                if(argc != 4)
                {
                    cout << "Usage: ./main [FILE] TFIND [KEY]\n";
                    return 1;
                }
                string keystr = argv[3];
                if(!isNumber(keystr))
                {
                    cout << "Key must be a number\n";
                    return 1;
                }
                
                int key = stoi(keystr);
                auto node = t->search(key);
                if(node != nullptr && !node->isDummy) {
                    cout << "Found: " << node->key << "\n";
                }
                else {
                    cout << "Not found\n";
                }
            }
            else if(command == "PRINT")
            {
                if(argc != 3)
                {
                    cout << "Usage: ./main [FILE] TPRINT\n";
                    return 1;
                }
                cout << t->print();
            }
            else if(command == "ISFULL")
            {
                if(argc != 3)
                {
                    cout << "Usage: ./main [FILE] TISFULL\n";
                    return 1;
                }
                if(t->isFull()) {
                    cout << "Tree is a full binary tree\n";
                }
                else {
                    cout << "Tree is NOT a full binary tree\n";
                }
            }
            else if(command == "BINARY")
            {
                if(argc != 3)
                {
                    cout << "Usage: ./main [FILE] TBINARY\n";
                    return 1;
                }
                try {
                    t->writeToFileBinary(file);
                    cout << "Tree saved in binary format to " << file << "\n";
                } 
                catch(const exception& e) {
                    cout << "Error: " << e.what() << "\n";
                    return 1;
                }
            }
            else if(command == "HELP" || command == "?")
            {
                cout << "Full Binary Tree commands:\n";
                cout << "  TADD <key>     - Add key to tree\n";
                cout << "  TREMOVE <key>  - Remove key from tree\n";
                cout << "  TFIND <key>    - Find key in tree\n";
                cout << "  TPRINT         - Print tree (various traversals)\n";
                cout << "  TISFULL        - Check if tree is full\n";
                cout << "  TBINARY        - Save tree in binary format\n";
                cout << "  THELP          - Show this help\n";
            }
            else
            {
                cout << "Unknown FbTree command: " << command << "\n";
                cout << "Use THELP for available commands\n";
                return 1;
            }
            break;
        }
        case 'H'://hash table
        {
            HashTableDouble *ht = new HashTableDouble(file, false);
            string command = &argv[2][1];
            
            if(command == "ADD")
            {
                if(argc != 5)
                {
                    printHelp();
                    delete ht;
                    return 0;
                }
                string keystr = argv[3];
                string valuestr = argv[4];
                if(!isNumber(keystr) || !isNumber(valuestr))
                {
                    cout << "Ключ или значение - не число";
                    delete ht;
                    return 1;
                }
                ht->insert(stoi(argv[3]), stoi(argv[4]));
                
                ht->writeToFile(file);
                
            }
            else if(command == "GET")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete ht;
                    return 0;
                }
                string keystr = argv[3];
                if(!isNumber(keystr))
                {
                    cout << "ключ - не число\n";
                    delete ht;
                    return 1;
                }
                try
                {
                    cout << ht->get(stoi(keystr)) << "\n";
                } catch(...)
                {
                    cout << "не найдено";
                }
            }
            else if(command == "REMOVE")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete ht;
                    return 0;
                }
                string keystr = argv[3];
                if(!isNumber(keystr))
                {
                    cout << "ключ - не число\n";
                    delete ht;
                    return 1;
                }

                ht->remove(stoi(keystr));
                
                ht->writeToFile(file);
                
            }
            else if(command == "FIND")
            {
                if(argc != 4)
                {
                    printHelp();
                    delete ht;
                    return 0;
                }
                string keystr = argv[3];
                if(!isNumber(keystr))
                {
                    cout << "ключ - не число\n";
                    delete ht;
                    return 1;
                }                
                if(ht->contains(stoi(keystr)))
                    cout << "Найдено\n";
                else
                    cout << "Не найдено\n";
            }
            else if(command == "PRINT")
            {
                if(argc != 3)
                {
                    printHelp();
                    delete ht;
                    return 0;
                }
                cout << ht->toString() << "\n";
            }
            else
            {
                cout << "Неизвестная операция\n";
                delete ht;
                return 1;
            }
            delete ht;
            break;
        }
        default:
        {
            cout << "Неизвестная структура\n";
            return 1;
        }
    }

    return 0;
}