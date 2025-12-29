#include "stack.hpp"

StackNode::StackNode(const std::string& value)
    : key(value), prev(nullptr)
{}

Stack::Stack()
    : top(nullptr)
{}

Stack::~Stack()
{
    deleteStack();
}

Stack::Stack(std::string& file, bool binary)
    : top(nullptr)
{
    std::ifstream ifs;
    if (binary)
        ifs.open(file, std::ios::binary);
    else
        ifs.open(file);

    if (!ifs)
        throw std::ios_base::failure("cant open file");

    if (binary)
    {
        size_t len;
        while (ifs.read(reinterpret_cast<char*>(&len), sizeof(len)))
        {
            std::string s(len, '\0');
            if (!ifs.read(&s[0], len + 1))
            {
                deleteStack();
                throw std::ios_base::failure("bad file");
            }
            push(s);
        }

        if (!ifs.eof())
        {
            deleteStack();
            throw std::ios_base::failure("bad file");
        }
    }
    else
    {
        std::string s;
        while (ifs >> s)
            push(s);
    }
}

void Stack::deleteStack()
{
    while (top)
    {
        StackNode* tmp = top;
        top = top->prev;
        delete tmp;
    }
}

void Stack::push(const std::string& key)
{
    StackNode* node = new StackNode(key);
    node->prev = top;
    top = node;
}

std::string Stack::pop()
{
    if (!top)
        throw std::out_of_range("stack is empty");

    StackNode* node = top;
    std::string result = node->key;

    top = node->prev;
    delete node;
    return result;
}

std::string Stack::toString()
{
    std::string result;
    for (StackNode* n = top; n; n = n->prev)
    {
        result += n->key;
        if (n->prev)
            result += ' ';
    }
    return result;
}


void Stack::writeToFileRec(std::ofstream& ofs, StackNode* node)
{
    if (!node) return;
    writeToFileRec(ofs, node->prev);
    ofs << node->key << ' ';
}

void Stack::writeToFile(std::string& file)
{
    std::ofstream ofs(file);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    writeToFileRec(ofs, top);
}

void Stack::writeToFileBinaryRec(std::ofstream& ofs, StackNode* node)
{
    if (!node) return;
    writeToFileBinaryRec(ofs, node->prev);

    size_t len = node->key.size();
    ofs.write(reinterpret_cast<char*>(&len), sizeof(len));
    ofs.write(node->key.c_str(), len + 1);
}

void Stack::writeToFileBinary(std::string& file)
{
    std::ofstream ofs(file, std::ios::binary);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    writeToFileBinaryRec(ofs, top);
}
