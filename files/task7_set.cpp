#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <memory>

template <class T>
class SetImpl {
public:
    virtual ~SetImpl() = default;
    virtual void add(const T&)            = 0;
    virtual void remove(const T&)         = 0;
    virtual bool contains(const T&) const = 0;
    virtual std::size_t size() const      = 0;
    virtual std::vector<T> dump() const   = 0;
};

template <class T>
class ArraySetImpl : public SetImpl<T> {
public:
    void add(const T& v) override {
        if (!contains(v)) m_data.push_back(v);
    }
    void remove(const T& v) override {
        m_data.erase(std::remove(m_data.begin(), m_data.end(), v), m_data.end());
    }
    bool contains(const T& v) const override {
        return std::find(m_data.begin(), m_data.end(), v) != m_data.end();
    }
    std::size_t size() const override { return m_data.size(); }
    std::vector<T> dump() const override { return m_data; }
private:
    std::vector<T> m_data;
};

template <class T>
class HashSetImpl : public SetImpl<T> {
public:
    void add(const T& v) override    { m_data.insert(v); }
    void remove(const T& v) override { m_data.erase(v); }
    bool contains(const T& v) const override { return m_data.count(v) > 0; }
    std::size_t size() const override { return m_data.size(); }
    std::vector<T> dump() const override {
        return std::vector<T>(m_data.begin(), m_data.end());
    }
private:
    std::unordered_set<T> m_data;
};

template <class T>
class Set {
public:
    Set() : m_impl(std::make_unique<ArraySetImpl<T>>()) {}

    void add(const T& v) {
        m_impl->add(v);
        if (m_impl->size() > 16 && dynamic_cast<ArraySetImpl<T>*>(m_impl.get()))
            switchImpl<HashSetImpl<T>>();
    }
    void remove(const T& v) {
        m_impl->remove(v);
        if (m_impl->size() < 8 && dynamic_cast<HashSetImpl<T>*>(m_impl.get()))
            switchImpl<ArraySetImpl<T>>();
    }
    bool contains(const T& v) const { return m_impl->contains(v); }
    std::size_t size() const { return m_impl->size(); }

    Set unite(const Set& other) const {
        Set r;
        for (auto& x : m_impl->dump())       r.add(x);
        for (auto& x : other.m_impl->dump()) r.add(x);
        return r;
    }
    Set intersect(const Set& other) const {
        Set r;
        for (auto& x : m_impl->dump())
            if (other.contains(x)) r.add(x);
        return r;
    }

private:
    template <class Impl>
    void switchImpl() {
        auto data = m_impl->dump();
        auto next = std::make_unique<Impl>();
        for (auto& x : data) next->add(x);
        m_impl = std::move(next);
    }

    std::unique_ptr<SetImpl<T>> m_impl;
};


int main() {
    Set<int> a, b;
    for (int i = 0; i < 20; ++i) a.add(i);
    for (int i = 15; i < 25; ++i) b.add(i);

    auto u = a.unite(b);
    auto x = a.intersect(b);

    std::cout << "|A|="    << a.size()
              << " |B|="   << b.size()
              << " |AuB|=" << u.size()
              << " |AnB|=" << x.size() << "\n";
}
