#include <iostream>
#include "vector.hpp"

int main() {
    Vector<int> a;
    a.push_back(1);
    a.push_back(2);

    Vector<int> b = a;      // copia
    Vector<int> c = std::move(a); // movimiento

    b.push_back(3);
    c.push_back(4);

    for (size_t i = 0; i < b.size(); i++) std::cout << b[i] << " ";
    std::cout << "\n";

    for (size_t i = 0; i < c.size(); i++) std::cout << c[i] << " ";
}
