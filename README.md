📘 Mini STL Vector – Custom C++ Dynamic Array

This project is a from-scratch implementation of a simplified std::vector, built to demonstrate mastery of:

Manual memory management

C++ templates

RAII

The Rule of Five

Placement new & explicit destruction

Dynamic resizing strategies

It’s an excellent learning project and a strong portfolio piece for C++ interviews.

🚀 Features
✔ Header-only templated Vector<T>

Fully generic container implemented using C++ templates.

✔ Manual memory handling

Uses ::operator new / ::operator delete to manage raw memory safely.

✔ Dynamic resizing (doubling strategy)

Automatically grows capacity when pushing elements.

✔ Rule of Five implementation

The class correctly defines:

Constructor

Destructor

Copy constructor

Copy assignment operator

Move constructor

Move assignment operator

Ensuring proper handling of ownership, deep copies, and move semantics.

✔ Placement new

Elements are constructed using placement new:

new (&data_[i]) T(...);


And explicitly destroyed when needed.

✔ Safe indexing

Both const and non-const overloads of operator[].

✔ Clean, lightweight API

Supports:

push_back

size

capacity

element access via operator[]

📂 Project Structure
/MiniVector
    Vector.hpp
    main.cpp (example usage)
    README.md


Vector.hpp contains the full implementation.

🧠 How It Works (Concept Overview)
🔹 Memory Model

The vector owns a raw block of uninitialized memory.
Elements are constructed manually only when needed.

🔹 Growing Strategy

When capacity is reached:

Allocate new memory (usually double current capacity)

Copy-construct elements into the new block

Destroy old elements

Release old memory

🔹 Copy Semantics

Copying performs a deep copy — every element is duplicated.

🔹 Move Semantics

Moving transfers ownership without allocating:

The new vector steals the pointer

The old vector is reset to an empty state

This is much more efficient and follows modern C++ best practices.

🧪 Example Usage
#include <iostream>
#include "Vector.hpp"

int main() {
    Vector<int> v;

    v.push_back(10);
    v.push_back(20);
    v.push_back(30);

    for (size_t i = 0; i < v.size(); i++) {
        std::cout << v[i] << std::endl;
    }

    return 0;
}

🔧 How to Build

Compile with any C++17+ compiler:

g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o vector_test

🎯 Purpose of This Project

This is not intended as a replacement for the standard library.
Instead, it is a learning and demonstration project built to understand:

What std::vector does internally

How memory and objects behave at a low level

How modern C++ handles ownership and movement

How to build safe abstractions over raw memory

It’s a perfect addition to a C++ portfolio or interview preparation.
