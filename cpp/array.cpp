#include "array.hpp"

Array::Array()
    : size(0), memorySize(0), memory(nullptr)
{
}

Array::~Array()
{
    delete[] memory;
}

Array::Array(std::string& file, bool binary)
    : Array()   // делегирование конструктору по умолчанию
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
                throw std::ios_base::failure("bad file");
            }

            add(std::string(buffer));
            delete[] buffer;
        }

        if (!ifs.eof())
            throw std::ios_base::failure("bad file");
    }
    else
    {
        std::ifstream ifs(file);
        if (!ifs)
            throw std::ios_base::failure("cant open file");

        std::string value;
        while (ifs >> value)
        {
            add(value);
        }
    }
}

void Array::resize()
{
    memorySize = size * 2 + (size == 0);
    std::string* newMemory = new std::string[memorySize];

    for (size_t i = 0; i < size; ++i)
        newMemory[i] = memory[i];

    delete[] memory;
    memory = newMemory;
}

bool Array::add(const std::string& key)
{
    if (size + 1 > memorySize)
        resize();

    memory[size++] = key;
    return true;
}

bool Array::add(const std::string& key, size_t index)
{
    if (index > size)
        return false;

    if (size + 1 > memorySize)
        resize();

    for (size_t i = size; i > index; --i)
        memory[i] = memory[i - 1];

    memory[index] = key;
    ++size;
    return true;
}

std::string Array::get(size_t index)
{
    if (index >= size)
        throw std::out_of_range("index out of range");

    return memory[index];
}

bool Array::remove(size_t index)
{
    if (index >= size)
        return false;

    for (size_t i = index; i + 1 < size; ++i)
        memory[i] = memory[i + 1];

    --size;
    return true;
}

bool Array::change(size_t index, const std::string& key)
{
    if (index >= size)
        return false;

    memory[index] = key;
    return true;
}

size_t Array::getSize()
{
    return size;
}

std::string Array::toString()
{
    if (size == 0)
        return "";

    std::string result = memory[0];
    for (size_t i = 1; i < size; ++i)
        result += " " + memory[i];

    return result;
}

void Array::writeToFile(std::string& file)
{
    std::ofstream ofs(file);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    ofs << toString();
}

void Array::writeToFileBinary(std::string& file)
{
    std::ofstream ofs(file, std::ios::binary);
    if (!ofs)
        throw std::ios_base::failure("cant open file");

    for (size_t i = 0; i < size; ++i)
    {
        size_t strSize = memory[i].size();
        ofs.write(reinterpret_cast<char*>(&strSize), sizeof(strSize));
        ofs.write(memory[i].c_str(), strSize + 1);
    }
}
