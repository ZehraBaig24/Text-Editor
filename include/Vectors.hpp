#ifndef VECTORS_HPP
#define VECTORS_HPP

#include <iostream>
template <typename T>
class Vector
{
    T *data_;
    int size_;
    int capacity_;

public:
    // Constructor
    Vector() : data_(nullptr), size_(0), capacity_(0) {}
    // Destructor
    ~Vector() { delete[] data_; }
    // Copy Constructor
    Vector(const Vector &other) : data_(nullptr), size_(other.size_), capacity_(other.size_)
    {
        if (capacity_ > 0)
        {
            data_ = new T[capacity_];
            for (int i = 0; i < size_; i++)
                data_[i] = other.data_[i];
        }
    }
    // Assignment Operator
    Vector &operator=(const Vector &other)
    {
        if (this == &other)
            return *this;
        T *fresh = nullptr;
        if (other.size_ > 0)
        {
            fresh = new T[other.size_];
            for (int i = 0; i < other.size_; i++)
                fresh[i] = other.data_[i];
        }
        delete[] data_;
        data_ = fresh;
        size_ = capacity_ = other.size_;
        return *this;
    }
    // Access Operations
    T &operator[](int i) { return data_[i]; }
    const T &operator[](int i) const { return data_[i]; }
    T &at(int i)
    {
        if (i < 0 || i >= size_)
            throw "Vector Index Out Of Range";
        return data_[i];
    }
    const T &at(int i) const
    {
        if (i < 0 || i >= size_)
            throw "Vector Index Out Of Range";
        return data_[i];
    }
    int capacity() const { return capacity_; }
    int size() const { return size_; }
    // Empty Vector Check
    bool empty() const { return (size_ == 0); }
    // Increase Vector Capacity
    void reserve(int newCapacity)
    {
        if (newCapacity <= capacity_)
            return;
        T *fresh = new T[newCapacity];
        for (int i = 0; i < size_; i++)
            fresh[i] = data_[i];
        delete[] data_;
        data_ = fresh;
        capacity_ = newCapacity;
    }
    // Vector Operations
    void pushback(T value) // Adds value into the first empty slot in the vector
    {
        if (size_ == capacity_)
            reserve(capacity_ == 0 ? 4 : capacity_ * 2);
        data_[size_++] = value;
    }
    void popback() // Removes the last added element from the vector
    {
        if (size_ > 0)
            size_--;
    }
    bool insert(int index, const T &value) // shifts all elements from index (i to i+1) forward before inserting the value at index i
    {
        if (index < 0 || index > size_)
            return false;
        if (size_ == capacity_)
            reserve(capacity_ == 0 ? 4 : capacity_ * 2);
        for (int i = size_; i > index; i--)
            data_[i] = data_[i - 1]; // shift right
        data_[index] = value;
        size_++;
        return true;
    }
    bool erase(int index) // shifts all elements towards the left until value at index i has been overwritten
    {
        if (index < 0 || index >= size_)
            return false;
        for (int i = index; i < size_ - 1; i++)
            data_[i] = data_[i + 1]; // shift left
        size_--;
        return true;
    }
    bool erase(int first, int last) // erases a group of elements beginning at index first and just before index last
    {
        if (first < 0 || last > size_ || first > last)
            return false;
        int count = last - first;
        for (int i = first; i + count < size_; i++)
            data_[i] = data_[i + count];
        size_ -= count;
        return true;
    }
    void clear() { size_ = 0; } // erases all elements in the vector
    int search_first(const T value) const // returns the first index with the value
    {
        for (int i = 0; i < size_; i++)
            if (data_[i] == value)
                return i;
        return -1;
    }
    // Vector<int> search_all(const T &value) const // returns a vector which has all indexes where the value is found
    // {
    //     Vector<int> Results;
    //     for (int i = 0; i < size_; i++)
    //         if (data_[i] == value)
    //             Results.pushback(i);
    //     return Results;
    // }
    // bool replace_first(const T &originalvalue, const T &newvalue) // returns true if the replacement was successful
    // {
    //     int i = search_first(originalvalue);
    //     bool found = (i != -1);
    //     if (found)
    //         data_[i] = newvalue;
    //     return found;
    // }
    // int replace_all(const T &originalvalue, const T &newvalue) // returns the total number of replacements done
    // {
    //     Vector<int> indexes = search_all(originalvalue);
    //     int total_Replacements = indexes.size();
    //     for (int r = 0; r < total_Replacements; r++)
    //         data_[indexes[r]] = newvalue;
    //     return total_Replacements;
    // }
    void print() const // prints the vector elements seperated by spaces
    {
        if (empty())
            return;
        for (int i = 0; i < size_; i++)
        {
            if (i > 0)
                std::cout << " ";
            std::cout << data_[i];
        }
    }
};

#endif // VECTORS_HPP
