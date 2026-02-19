#include <iostream>
#include <vector>
#include <string>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(double price) = 0;
};

class Stock {
    std::string symbol;
    double price;
    std::vector<Observer*> observers;
public:
    Stock(std::string s, double p) : symbol(s), price(p) {}
    void attach(Observer* o) { observers.push_back(o); }
    void setPrice(double p) {
        price = p;
        notify();
    }
    void notify() {
        for (auto o : observers) o->update(price);
    }
};

class Investor : public Observer {
    std::string name;
public:
    Investor(std::string n) : name(n) {}
    void update(double p) override {
        std::cout << "Inversor " << name << " notificado. Nuevo precio: " << p << std::endl;
    }
};

int main() {
    Stock apple("AAPL", 150.0);
    Investor i1("Sebastian");
    Investor i2("Hilda");

    apple.attach(&i1);
    apple.attach(&i2);

    apple.setPrice(155.5);
    apple.setPrice(160.0);

    return 0;
}