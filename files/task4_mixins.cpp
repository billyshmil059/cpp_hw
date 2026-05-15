#include <iostream>
#include <cassert>
#include <cstddef>

template <class T>
class less_than_comparable {
public:
    friend bool operator> (const T& a, const T& b) { return  b < a; }
    friend bool operator<=(const T& a, const T& b) { return !(b < a); }
    friend bool operator>=(const T& a, const T& b) { return !(a < b); }
    friend bool operator==(const T& a, const T& b) { return !(a < b) && !(b < a); }
    friend bool operator!=(const T& a, const T& b) { return  (a < b) ||  (b < a); }
};

template <class T>
class counter {
public:
    counter()               { ++s_count; }
    counter(const counter&) { ++s_count; }
    ~counter()              { --s_count; }
    static std::size_t count() { return s_count; }
private:
    static std::size_t s_count;
};

template <class T>
std::size_t counter<T>::s_count = 0;


class Number : public less_than_comparable<Number>, public counter<Number> {
public:
    Number(int value) : m_value(value) {}
    int value() const { return m_value; }
    bool operator<(const Number& other) const { return m_value < other.m_value; }
private:
    int m_value;
};

int main() {
    Number one{1};
    Number two{2};
    Number three{3};
    Number four{4};

    assert(one  >= one);
    assert(three <= four);
    assert(two  == two);
    assert(three >  two);
    assert(one  <  two);

    std::cout << "Count: " << counter<Number>::count() << std::endl;
}
