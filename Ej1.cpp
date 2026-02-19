#include <iostream>
#include <vector>
#include <thread>
#include <mutex>

class Account {
    double balance;
    std::mutex mtx;
public:
    Account(double b) : balance(b) {}
    void deposit(double a) { std::lock_guard<std::mutex> l(mtx); balance += a; }
    void withdraw(double a) { std::lock_guard<std::mutex> l(mtx); balance -= a; }
    double get() { return balance; }
};

class TransactionManager {
    TransactionManager() {}
public:
    static TransactionManager& getInstance() {
        static TransactionManager instance;
        return instance;
    }
    void deposit(Account* a, double amt) { a->deposit(amt); }
    void withdraw(Account* a, double amt) { a->withdraw(amt); }
};

int main() {
    auto& manager = TransactionManager::getInstance();
    Account acc(1000);
    std::vector<std::thread> threads;
    for (int i = 0; i < 10; ++i) {
        threads.emplace_back([&]() {
            manager.deposit(&acc, 100);
            manager.withdraw(&acc, 50);
        });
    }
    for (auto& t : threads) t.join();
    std::cout << "Account: A1 | Final Balance: " << acc.get() << std::endl;
    return 0;
}