#include <iostream>
#include <string>
#include <vector>

struct CheckPoint {
    std::string name;
    double latitude;
    double longitude;
    bool mandatory;
    double penalty;
};

class CpBuilder {
public:
    virtual ~CpBuilder() = default;
    virtual void process(int index, const CheckPoint& cp) = 0;
};

class TextBuilder : public CpBuilder {
public:
    void process(int index, const CheckPoint& cp) override {
        std::cout << index << ". " << cp.name
                  << " (" << cp.latitude << ", " << cp.longitude << ") ";
        if (cp.mandatory) std::cout << "незачёт СУ";
        else              std::cout << cp.penalty << " ч";
        std::cout << "\n";
    }
};

class PenaltySumBuilder : public CpBuilder {
public:
    void process(int, const CheckPoint& cp) override {
        if (!cp.mandatory) m_sum += cp.penalty;
    }
    double total() const { return m_sum; }
private:
    double m_sum = 0.0;
};

class TableBuilder : public CpBuilder {
public:
    void process(int index, const CheckPoint& cp) override {
        if (index == 1)
            std::cout << "| #  | name | lat | lon | penalty |\n";
        std::cout << "| " << index << " | " << cp.name
                  << " | " << cp.latitude << " | " << cp.longitude << " | ";
        if (cp.mandatory) std::cout << "незачёт СУ";
        else              std::cout << cp.penalty << " ч";
        std::cout << " |\n";
    }
};

void buildRoute(const std::vector<CheckPoint>& route, CpBuilder& b) {
    int i = 1;
    for (const auto& cp : route) b.process(i++, cp);
}


int main() {
    std::vector<CheckPoint> route = {
        {"Старт", 55.7, 37.6, true,  0.0},
        {"Брод",  55.8, 37.7, false, 0.5},
        {"Овраг", 55.9, 37.8, false, 1.0},
        {"Финиш", 56.0, 37.9, true,  0.0},
    };

    TextBuilder t;
    buildRoute(route, t);

    PenaltySumBuilder p;
    buildRoute(route, p);
    std::cout << "штраф: " << p.total() << " ч\n";

    TableBuilder tb;
    buildRoute(route, tb);
}
