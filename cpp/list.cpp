#include "list.hpp"

ListNode::ListNode(const std::string& value)
    : next(nullptr), prev(nullptr), key(value)
{
}

List::List()
    : head(nullptr), tail(nullptr)
{
}

List::~List()
{
    clear();
}

List::List(const std::string& file, bool binary)
    : List()
{
    if (binary)
    {
        std::ifstream ifs(file, std::ios::binary);
        if (!ifs)
            throw std::ios_base::failure("cant open file");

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

            addTail(buffer);
            delete[] buffer;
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

        std::string value;
        while (ifs >> value)
            addTail(value);
    }
}

void List::clear()
{
    while (head)
    {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
}

bool List::insert(const std::string& key, size_t index)
{
    if (index == 0)
    {
        addHead(key);
        return true;
    }

    ListNode* node = head;
    for (size_t i = 0; i + 1 < index && node; ++i)
        node = node->next;

    if (!node)
        return false;

    if (node == tail)
    {
        addTail(key);
        return true;
    }

    auto* newNode = new ListNode(key);
    newNode->next = node->next;
    newNode->prev = node;
    node->next->prev = newNode;
    node->next = newNode;

    return true;
}

bool List::remove(size_t index)
{
    if (!head)
        return false;

    if (index == 0)
        return removeHead();

    ListNode* node = head;
    for (size_t i = 0; i + 1 < index && node; ++i)
        node = node->next;

    if (!node || !node->next)
        return false;

    if (node->next == tail)
        return removeTail();

    ListNode* toDelete = node->next;
    node->next = toDelete->next;
    toDelete->next->prev = node;
    delete toDelete;

    return true;
}

void List::addHead(const std::string& key)
{
    auto* node = new ListNode(key);

    if (!head)
    {
        head = tail = node;
        return;
    }

    node->next = head;
    head->prev = node;
    head = node;
}

void List::addTail(const std::string& key)
{
    auto* node = new ListNode(key);

    if (!tail)
    {
        head = tail = node;
        return;
    }

    node->prev = tail;
    tail->next = node;
    tail = node;
}

bool List::removeHead()
{
    if (!head)
        return false;

    if (head == tail)
    {
        delete head;
        head = tail = nullptr;
        return true;
    }

    ListNode* toDelete = head;
    head = head->next;
    head->prev = nullptr;
    delete toDelete;

    return true;
}

bool List::removeTail()
{
    if (!tail)
        return false;

    if (head == tail)
    {
        delete tail;
        head = tail = nullptr;
        return true;
    }

    ListNode* toDelete = tail;
    tail = tail->prev;
    tail->next = nullptr;
    delete toDelete;

    return true;
}

std::string List::toStringFromHead() const
{
    std::string result;
    for (ListNode* node = head; node; node = node->next)
    {
        result += node->key;
        if (node->next)
            result += ' ';
    }
    return result;
}

std::string List::toStringFromTail() const
{
    std::string result;
    for (ListNode* node = tail; node; node = node->prev)
    {
        result += node->key;
        if (node->prev)
            result += ' ';
    }
    return result;
}

bool List::removeKey(const std::string& key, size_t num)
{
    if (num == 0)
        return false;

    size_t count = 0;
    for (ListNode* node = head; node; node = node->next)
    {
        if (node->key == key && ++count == num)
        {
            if (node == head)
                return removeHead();
            if (node == tail)
                return removeTail();

            node->prev->next = node->next;
            node->next->prev = node->prev;
            delete node;
            return true;
        }
    }
    return false;
}

ListNode* List::find(const std::string& key, size_t num)
{
    if (num == 0)
        return nullptr;

    size_t count = 0;
    for (ListNode* node = head; node; node = node->next)
    {
        if (node->key == key && ++count == num)
            return node;
    }
    return nullptr;
}

void List::writeToFile(const std::string& file) const
{
    std::ofstream ofs(file);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    ofs << toStringFromHead();
}

void List::writeToFileBinary(const std::string& file) const
{
    std::ofstream ofs(file, std::ios::binary);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    for (ListNode* node = head; node; node = node->next)
    {
        size_t size = node->key.size();
        ofs.write(reinterpret_cast<char*>(&size), sizeof(size));
        ofs.write(node->key.c_str(), size + 1);
    }
}
