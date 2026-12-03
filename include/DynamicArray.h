#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H
#include <iostream>
//declare dynamicarray class

template <typename T>
class DynamicArray{

    private:

    T* data;
    int capacity;
    int size;
    void reallocate(){
        capacity *= 2;
        T* newdata = new T[capacity];
        for (int i = 0; i< size; ++i){
            newdata[i] = data[i];
        }
        delete[] data;
        data = newdata;
        newdata = nullptr;
    }

    public:

    DynamicArray(): capacity(4), size(0){
        data = new T[capacity];
    }
    ~DynamicArray(){
        delete[] data;
    }

    // Copy Constructor
    DynamicArray(const DynamicArray& other) : capacity(other.capacity), size(other.size) {
        data = new T[capacity];
        for (int i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }

    // Copy Assignment Operator
    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this;
        delete[] data;
        capacity = other.capacity;
        size = other.size;
        data = new T[capacity];
        for (int i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
        return *this;
    }

    T& operator[](int index){
        return data[index];
    }

    const T& operator[](int index) const{
        return data[index];
    }

    int getSize() const{
        return size;
    }

    void push(const T& element){
        if (size == capacity){reallocate();}
        data[size++] = element;
    }

    void insert(const T& element, int index){
        if (index < 0 || index > size){return;}
        if (size == capacity){reallocate();}
        for (int i = size; i > index; --i){
            data[i] = data[i - 1];
        }
        data[index] = element;
        size++;
    }

    T pop(int index){
        if (index < 0 || index >= size){return T();}
        T temp = data[index];
        size--;
        for (int i = index; i < size; ++i){
            data[i] = data[i + 1];
        }
        return temp;
    }

    T pop(){
        if (size <= 0){return T();}
        T temp = data[--size];
        return temp;
    }

    void clear(){
        size = 0;
        capacity = 4;
        T* newdata = new T[capacity];
        delete[] data;
        data = newdata;
        newdata = nullptr;
    }

    void print(){
        for (int i = 0; i < size; i++){
            std::cout << data[i] << " ";
        }
        std::cout << "\n";
    }
};

#endif
