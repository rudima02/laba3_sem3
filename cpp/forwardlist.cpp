#include "forwardlist.hpp"

ForwardListNode::ForwardListNode(const std::string& value)
    : next(nullptr), key(value)
{
}

ForwardList::ForwardList()
    : head(nullptr)
{
}

ForwardList::~ForwardList()
{
    clear();
}

ForwardList::ForwardList(const std::string& file, bool binary)
    : ForwardList()
{
    if (binary)
    {
        std::ifstream ifs(file, std::ios::binary);
        if (!ifs)
            throw std::ios_base::failure("cant open file");

        ForwardListNode* tail = nullptr;
        size_t strSize;

        while (ifs.read(reinterpret_cast<char*>(&strSize), sizeof(strSize)))
        {
            char* buffer = new char[strSize + 1];

            if (!ifs.read(buffer, strSize + 1))
            {
                delete[] buffer;
                clear();
                throw std::ios_base::failure("bad file");
            }

            auto* node = new ForwardListNode(buffer);
            delete[] buffer;

            if (!head)
            {
                head = node;
                tail = node;
            }
            else
            {
                tail->next = node;
                tail = node;
            }
        }

        if (!ifs.eof())
        {
            clear();
            throw std::ios_base::failure("bad file");
        }
    }
    else
    {
        std::ifstream ifs(file);
        if (!ifs)
            throw std::ios_base::failure("cant open file");

        ForwardListNode* tail = nullptr;
        std::string value;

        while (ifs >> value)
        {
            auto* node = new ForwardListNode(value);

            if (!head)
            {
                head = node;
                tail = node;
            }
            else
            {
                tail->next = node;
                tail = node;
            }
        }
    }
}

void ForwardList::clear()
{
    while (head)
    {
        ForwardListNode* next = head->next;
        delete head;
        head = next;
    }
}

bool ForwardList::insert(const std::string& key, size_t index)
{
    if (index == 0)
    {
        addHead(key);
        return true;
    }

    ForwardListNode* node = head;
    for (size_t i = 0; i + 1 < index && node; ++i)
        node = node->next;

    if (!node)
        return false;

    auto* newNode = new ForwardListNode(key);
    newNode->next = node->next;
    node->next = newNode;

    return true;
}

bool ForwardList::remove(size_t index)
{
    if (!head)
        return false;

    if (index == 0)
        return removeHead();

    ForwardListNode* node = head;
    for (size_t i = 0; i + 1 < index && node; ++i)
        node = node->next;

    if (!node || !node->next)
        return false;

    ForwardListNode* toDelete = node->next;
    node->next = toDelete->next;
    delete toDelete;

    return true;
}

void ForwardList::addHead(const std::string& key)
{
    auto* node = new ForwardListNode(key);
    node->next = head;
    head = node;
}

void ForwardList::addTail(const std::string& key)
{
    auto* node = new ForwardListNode(key);

    if (!head)
    {
        head = node;
        return;
    }

    ForwardListNode* cur = head;
    while (cur->next)
        cur = cur->next;

    cur->next = node;
}

bool ForwardList::removeHead()
{
    if (!head)
        return false;

    ForwardListNode* toDelete = head;
    head = head->next;
    delete toDelete;

    return true;
}

bool ForwardList::removeTail()
{
    if (!head)
        return false;

    if (!head->next)
        return removeHead();

    ForwardListNode* node = head;
    while (node->next->next)
        node = node->next;

    delete node->next;
    node->next = nullptr;

    return true;
}

std::string ForwardList::toStringFromHead() const
{
    std::string result;
    for (ForwardListNode* node = head; node; node = node->next)
    {
        result += node->key;
        if (node->next)
            result += ' ';
    }
    return result;
}

void ForwardList::toStringFromTailRec(std::string& s, ForwardListNode* node) const
{
    if (!node)
        return;

    toStringFromTailRec(s, node->next);
    s += node->key + " ";
}

std::string ForwardList::toStringFromTail() const
{
    if (!head)
        return "";

    std::string result;
    toStringFromTailRec(result, head->next);
    return result + head->key;
}

bool ForwardList::removeKey(const std::string& key, size_t num)
{
    if (!head || num == 0)
        return false;

    size_t count = 0;

    if (head->key == key && ++count == num)
        return removeHead();

    ForwardListNode* node = head;
    while (node->next)
    {
        if (node->next->key == key && ++count == num)
        {
            ForwardListNode* toDelete = node->next;
            node->next = toDelete->next;
            delete toDelete;
            return true;
        }
        node = node->next;
    }
    return false;
}

ForwardListNode* ForwardList::find(const std::string& key, size_t num)
{
    if (num == 0)
        return nullptr;

    size_t count = 0;
    for (ForwardListNode* node = head; node; node = node->next)
    {
        if (node->key == key && ++count == num)
            return node;
    }
    return nullptr;
}

void ForwardList::writeToFile(const std::string& file) const
{
    std::ofstream ofs(file);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    ofs << toStringFromHead();
}

void ForwardList::writeToFileBinary(const std::string& file) const
{
    std::ofstream ofs(file, std::ios::binary);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    for (ForwardListNode* node = head; node; node = node->next)
    {
        size_t strSize = node->key.size();
        ofs.write(reinterpret_cast<char*>(&strSize), sizeof(strSize));
        ofs.write(node->key.c_str(), strSize + 1);
    }
}
