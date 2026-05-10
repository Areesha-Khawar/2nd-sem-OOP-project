#pragma once
#include <iostream>

template <class T>
class Storage
{
private:
    T* data;
    int count;
    static const int MAX = 100;

public:
    Storage()
    {
        count = 0;
        data = new T[MAX];
    }

    ~Storage()
    {
        delete[] data;
    }

    void add(const T& obj)
    {
        if (count >= MAX)
        {
            std::cout << "Storage limit reached.\n";
            return;
        }
        data[count++] = obj;
    }

    int size() const
    {
        return count;
    }

    T* getAll()
    {
        return data;
    }

    T* operator[](int index)
    {
        if (index < 0 || index >= count)
            return nullptr;
        return &data[index];
    }

    T* findById(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (data[i].getId() == id)
                return &data[i];
        }
        return nullptr;
    }

    bool removeById(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (data[i].getId() == id)
            {
                for (int j = i; j < count - 1; j++)
                    data[j] = data[j + 1];
                count--;
                return true;
            }
        }
        return false;
    }
};
