#pragma once
#include <cstdlib>
#include <stdexcept>

template<typename T>
class Vector {
public:
    //null constructor
    Vector()
        : data_(nullptr), size_(0), capacity_(0) {}

    //constructor with capacity
    explicit Vector(size_t capacity)
        : data_(static_cast<T*>(malloc(sizeof(T) * capacity))),
          size_(0),
          capacity_(capacity) {}

    //destructor
    ~Vector() {
        clear();
        free(data_);
    }

    // push_back method
    void push_back(const T& value) {
        if (size_ == capacity_) {
            grow();
        }
        new (&data_[size_]) T(value); // placement new
        size_++;
    }

    // operator[]
    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("index out of range");
        }
        return data_[index];
    }

    // const operator[]
    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("index out of range");
        }
        return data_[index];
    }
    // size method
    size_t size() const { return size_; }
    // capacity method
    size_t capacity() const { return capacity_; }

    // clear method
    void clear() {
        for (size_t i = 0; i < size_; i++) {
            data_[i].~T();
        }
        size_ = 0;
    }


    // copy constructor
    Vector(const Vector& other)
        : data_(nullptr), size_(other.size_), capacity_(other.capacity_) 
    {
        if (capacity_ > 0) {
            data_ = static_cast<T*>(malloc(sizeof(T) * capacity_));
            for (size_t i = 0; i < size_; i++) {
                new (&data_[i]) T(other.data_[i]); // copy each element
            }
        }
    }

    // copy assignment operator
    Vector& operator=(const Vector& other) {
        if (this != &other) {               // avoid self-assignment
            clear();
            free(data_);

            size_ = other.size_;
            capacity_ = other.capacity_;

            if (capacity_ > 0) {
                data_ = static_cast<T*>(malloc(sizeof(T) * capacity_));
                for (size_t i = 0; i < size_; i++) {
                    new (&data_[i]) T(other.data_[i]);
                }
            } else {
                data_ = nullptr;
            }
        }
        return *this;
    }

    // move constructor
    Vector(Vector&& other) noexcept
        : data_(other.data_),
        size_(other.size_),
        capacity_(other.capacity_)
    {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    // move assignment operator
    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            clear();
            free(data_);

            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;

            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

   
private:
    // grow method to increase capacity
    void grow() {
        // Double the capacity
        size_t new_cap = capacity_ == 0 ? 1 : capacity_ * 2;
        T* new_mem = static_cast<T*>(malloc(sizeof(T) * new_cap));

        // Move/copy elements and destroy old ones
        for (size_t i = 0; i < size_; i++) {
            new (&new_mem[i]) T(data_[i]);
            data_[i].~T();
        }
        // Free old memory and update pointers
        free(data_);
        data_ = new_mem;
        capacity_ = new_cap;
    }

    T* data_; // pointer to the data
    size_t size_; // current size
    size_t capacity_; // current capacity
};
