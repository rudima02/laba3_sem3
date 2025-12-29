#pragma once

#include <string>
#include <fstream>

class Array
{
private:
    size_t size;
    size_t memorySize;
    std::string* memory;

    void resize();

public:
    Array();
    Array(const std::string& file, bool binary);
    ~Array();

    bool add(const std::string& key);
    bool add(const std::string& key, size_t index);

    std::string get(size_t index) const;
    bool remove(size_t index);
    bool change(size_t index, const std::string& key);

    size_t getSize() const;
    std::string toString() const;

    void writeToFile(const std::string& file) const;
    void writeToFileBinary(const std::string& file) const;
};
