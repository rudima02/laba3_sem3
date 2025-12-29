#include "queue.hpp"

QueueNode::QueueNode(const std::string& value)
    : key(value), next(nullptr)
{}


Queue::Queue()
    : top(nullptr), bot(nullptr)
{}

Queue::~Queue()
{
    deleteQueue();
}

Queue::Queue(std::string& file, bool binary)
    : top(nullptr), bot(nullptr)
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
                deleteQueue();
                throw std::ios_base::failure("bad file");
            }
            push(s);
        }

        if (!ifs.eof())
        {
            deleteQueue();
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


void Queue::deleteQueue()
{
    while (bot)
    {
        QueueNode* tmp = bot;
        bot = bot->next;
        delete tmp;
    }
    top = nullptr;
}


void Queue::push(const std::string& key)
{
    QueueNode* node = new QueueNode(key);

    if (!top)
    {
        bot = top = node;
        return;
    }

    top->next = node;
    top = node;
}

std::string Queue::pop()
{
    if (!bot)
        throw std::out_of_range("queue is empty");

    QueueNode* node = bot;
    std::string result = node->key;

    bot = node->next;
    if (!bot)
        top = nullptr;

    delete node;
    return result;
}


std::string Queue::toString()
{
    std::string result;
    for (QueueNode* n = bot; n; n = n->next)
    {
        result += n->key;
        if (n->next)
            result += ' ';
    }
    return result;
}

void Queue::writeToFile(std::string& file)
{
    std::ofstream ofs(file);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    ofs << toString();
}

void Queue::writeToFileBinary(std::string& file)
{
    std::ofstream ofs(file, std::ios::binary);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    for (QueueNode* n = bot; n; n = n->next)
    {
        size_t len = n->key.size();
        ofs.write(reinterpret_cast<char*>(&len), sizeof(len));
        ofs.write(n->key.c_str(), len + 1);
    }
}
