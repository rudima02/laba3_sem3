#include "hashtabledouble.hpp"

HashTableDouble::HashTableDouble(size_t cap)
    : size(0), capacity(cap), table(new Entry*[cap])
{
    initTable();
}

HashTableDouble::~HashTableDouble()
{
    freeTable(table, capacity);
}

HashTableDouble::HashTableDouble(const std::string& file, bool binary)
    : size(0), capacity(2), table(new Entry*[2])
{
    initTable();

    if (binary)
    {
        std::ifstream ifs(file, std::ios::binary);
        if (!ifs)
            throw std::ios_base::failure("cant open file");

        int key, value;
        while (ifs.read(reinterpret_cast<char*>(&key), sizeof(key)))
        {
            if (!ifs.read(reinterpret_cast<char*>(&value), sizeof(value)))
            {
                freeTable(table, capacity);
                throw std::ios_base::failure("bad file");
            }
            insert(key, value);
        }

        if (!ifs.eof())
        {
            freeTable(table, capacity);
            throw std::ios_base::failure("bad file");
        }
    }
    else
    {
        std::ifstream ifs(file);
        if (!ifs)
            throw std::ios_base::failure("cant open file");

        std::string token;
        while (ifs >> token)
        {
            auto pos = token.find(':');
            if (pos == std::string::npos)
            {
                freeTable(table, capacity);
                throw std::ios_base::failure("bad file");
            }

            try
            {
                int key = std::stoi(token.substr(0, pos));
                int val = std::stoi(token.substr(pos + 1));
                insert(key, val);
            }
            catch (...)
            {
                freeTable(table, capacity);
                throw std::ios_base::failure("bad file");
            }
        }
    }
}

void HashTableDouble::initTable()
{
    for (size_t i = 0; i < capacity; ++i)
        table[i] = nullptr;
}

void HashTableDouble::freeTable(Entry** t, size_t cap)
{
    if (!t) return;

    for (size_t i = 0; i < cap; ++i)
        delete t[i];

    delete[] t;
}

void HashTableDouble::rehash()
{
    Entry** oldTable = table;
    size_t oldCap = capacity;

    size = 0;
    capacity = capacity * 2 + 1;

    while (true)
    {
        bool prime = true;
        for (size_t i = 3; i * i <= capacity; i += 2)
        {
            if (capacity % i == 0)
            {
                prime = false;
                break;
            }
        }
        if (prime) break;
        capacity += 2;
    }

    table = new Entry*[capacity];
    initTable();

    for (size_t i = 0; i < oldCap; ++i)
    {
        if (oldTable[i] && !oldTable[i]->deleted)
            insert(oldTable[i]->key, oldTable[i]->value);
    }

    freeTable(oldTable, oldCap);
}

size_t HashTableDouble::hash1(int key) const
{
    double x = std::abs(key * 0.6180339887);
    return static_cast<size_t>((x - static_cast<size_t>(x)) * capacity);
}

size_t HashTableDouble::hash2(int key) const
{
    return (key % (capacity - 1)) + 1;
}

bool HashTableDouble::contains(int key) const
{
    size_t h1 = hash1(key);
    size_t h2 = hash2(key);

    for (size_t i = 0; i < capacity; ++i)
    {
        size_t h = (h1 + i * h2) % capacity;
        if (!table[h])
            return false;

        if (table[h]->key == key)
            return !table[h]->deleted;
    }
    return false;
}

void HashTableDouble::insert(int key, int value)
{
    if (static_cast<double>(size) / capacity > MAX_LOAD)
        rehash();

    size_t h1 = hash1(key);
    size_t h2 = hash2(key);

    for (size_t i = 0; i < capacity; ++i)
    {
        size_t h = (h1 + i * h2) % capacity;

        if (!table[h])
        {
            table[h] = new Entry{key, value, false};
            ++size;
            return;
        }

        if (table[h]->key == key)
        {
            table[h]->value = value;
            table[h]->deleted = false;
            return;
        }
    }

    rehash();
    insert(key, value);
}

bool HashTableDouble::remove(int key)
{
    size_t h1 = hash1(key);
    size_t h2 = hash2(key);

    for (size_t i = 0; i < capacity; ++i)
    {
        size_t h = (h1 + i * h2) % capacity;

        if (!table[h])
            return false;

        if (table[h]->key == key && !table[h]->deleted)
        {
            table[h]->deleted = true;
            return true;
        }
    }
    return false;
}

int HashTableDouble::get(int key) const
{
    size_t h1 = hash1(key);
    size_t h2 = hash2(key);

    for (size_t i = 0; i < capacity; ++i)
    {
        size_t h = (h1 + i * h2) % capacity;

        if (!table[h])
            throw std::out_of_range("not found");

        if (table[h]->key == key)
        {
            if (table[h]->deleted)
                throw std::out_of_range("deleted");
            return table[h]->value;
        }
    }
    throw std::out_of_range("not found");
}

std::string HashTableDouble::toString() const
{
    std::string result;
    for (size_t i = 0; i < capacity; ++i)
    {
        if (table[i] && !table[i]->deleted)
        {
            result += std::to_string(table[i]->key)
                   + " : "
                   + std::to_string(table[i]->value)
                   + "\n";
        }
    }
    return result;
}

void HashTableDouble::writeToFile(const std::string& file) const
{
    std::ofstream ofs(file);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    for (size_t i = 0; i < capacity; ++i)
    {
        if (table[i] && !table[i]->deleted)
            ofs << table[i]->key << ":" << table[i]->value << " ";
    }
}

void HashTableDouble::writeToFileBinary(const std::string& file) const
{
    std::ofstream ofs(file, std::ios::binary);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    for (size_t i = 0; i < capacity; ++i)
    {
        if (table[i] && !table[i]->deleted)
        {
            ofs.write(reinterpret_cast<char*>(&table[i]->key), sizeof(int));
            ofs.write(reinterpret_cast<char*>(&table[i]->value), sizeof(int));
        }
    }
}
