#include <iostream>
#include <map>
#include <unordered_map>
#include <string>

using Context = std::map<std::string, double>;

class ExpressionFactory;

class Expression {
public:
    virtual ~Expression() = default;
    virtual void print(std::ostream&) const          = 0;
    virtual double calculate(const Context&) const   = 0;
    virtual void releaseChildren(ExpressionFactory&) {}
};

class Constant : public Expression {
public:
    explicit Constant(double v) : m_value(v) {}
    void print(std::ostream& os) const override { os << m_value; }
    double calculate(const Context&) const override { return m_value; }
    double value() const { return m_value; }
private:
    double m_value;
};

class Variable : public Expression {
public:
    explicit Variable(std::string n) : m_name(std::move(n)) {}
    void print(std::ostream& os) const override { os << m_name; }
    double calculate(const Context& ctx) const override { return ctx.at(m_name); }
    const std::string& name() const { return m_name; }
private:
    std::string m_name;
};

class BinaryOp : public Expression {
public:
    BinaryOp(Expression* l, Expression* r) : m_l(l), m_r(r) {}
    void releaseChildren(ExpressionFactory& f) override;
    ~BinaryOp() override;
protected:
    Expression* m_l;
    Expression* m_r;
};

class Addition : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    void print(std::ostream& os) const override {
        os << "("; m_l->print(os); os << " + "; m_r->print(os); os << ")";
    }
    double calculate(const Context& c) const override {
        return m_l->calculate(c) + m_r->calculate(c);
    }
};

class Subtraction : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    void print(std::ostream& os) const override {
        os << "("; m_l->print(os); os << " - "; m_r->print(os); os << ")";
    }
    double calculate(const Context& c) const override {
        return m_l->calculate(c) - m_r->calculate(c);
    }
};

class Multiplication : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    void print(std::ostream& os) const override {
        os << "("; m_l->print(os); os << " * "; m_r->print(os); os << ")";
    }
    double calculate(const Context& c) const override {
        return m_l->calculate(c) * m_r->calculate(c);
    }
};


class ExpressionFactory {
public:
    ExpressionFactory() {
        for (int i = -5; i <= 256; ++i)
            m_cached[i] = new Constant(static_cast<double>(i));
        s_current = this;
    }
    ~ExpressionFactory() {
        for (auto& [_, c] : m_cached) delete c;
        for (auto& [_, s] : m_extra)  delete s.ptr;
        for (auto& [_, s] : m_vars)   delete s.ptr;
        if (s_current == this) s_current = nullptr;
    }

    Constant* createConstant(double v) {
        int iv = static_cast<int>(v);
        if (v == iv && iv >= -5 && iv <= 256) return m_cached[iv];
        auto it = m_extra.find(v);
        if (it != m_extra.end()) { ++it->second.refs; return it->second.ptr; }
        auto* c = new Constant(v);
        m_extra[v] = {c, 1};
        return c;
    }

    Variable* createVariable(const std::string& name) {
        auto it = m_vars.find(name);
        if (it != m_vars.end()) { ++it->second.refs; return it->second.ptr; }
        auto* v = new Variable(name);
        m_vars[name] = {v, 1};
        return v;
    }

    void release(Expression* e) {
        if (!e) return;
        if (auto* c = dynamic_cast<Constant*>(e)) {
            double v = c->value();
            int iv = static_cast<int>(v);
            if (v == iv && iv >= -5 && iv <= 256 && m_cached[iv] == c) return;
            auto it = m_extra.find(v);
            if (it != m_extra.end() && --it->second.refs == 0) {
                delete it->second.ptr;
                m_extra.erase(it);
            }
            return;
        }
        if (auto* v = dynamic_cast<Variable*>(e)) {
            auto it = m_vars.find(v->name());
            if (it != m_vars.end() && --it->second.refs == 0) {
                delete it->second.ptr;
                m_vars.erase(it);
            }
            return;
        }
        e->releaseChildren(*this);
        delete e;
    }

    static ExpressionFactory* current() { return s_current; }

private:
    struct CSlot { Constant* ptr; int refs; };
    struct VSlot { Variable* ptr; int refs; };

    std::map<int, Constant*>               m_cached;
    std::unordered_map<double, CSlot>      m_extra;
    std::unordered_map<std::string, VSlot> m_vars;

    static ExpressionFactory* s_current;
};

ExpressionFactory* ExpressionFactory::s_current = nullptr;

void BinaryOp::releaseChildren(ExpressionFactory& f) {
    if (m_l) { f.release(m_l); m_l = nullptr; }
    if (m_r) { f.release(m_r); m_r = nullptr; }
}

BinaryOp::~BinaryOp() {
    if (auto* f = ExpressionFactory::current()) releaseChildren(*f);
}


int main() {
    ExpressionFactory factory;
    Constant* c = factory.createConstant(2);
    Variable* v = factory.createVariable("x");
    Addition* expression = new Addition(c, v);

    Context context;
    context["x"] = 3;

    std::cout << expression->calculate(context) << std::endl;

    delete expression;
}
