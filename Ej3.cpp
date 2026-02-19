#include <iostream>
#include <vector>
#include <memory>
#include <string>

class Component {
public:
    virtual ~Component() = default;
    virtual void mostrar(int depth) = 0;
};

class File : public Component {
    std::string name;
public:
    File(std::string n) : name(n) {}
    void mostrar(int depth) override {
        std::cout << std::string(depth, '-') << " Archivo: " << name << std::endl;
    }
};

class Folder : public Component {
    std::string name;
    std::vector<std::shared_ptr<Component>> children;
public:
    Folder(std::string n) : name(n) {}
    void add(std::shared_ptr<Component> c) { children.push_back(c); }
    void mostrar(int depth) override {
        std::cout << std::string(depth, '+') << " Carpeta: " << name << std::endl;
        for (auto& child : children) child->mostrar(depth + 2);
    }
};

int main() {
    auto root = std::make_shared<Folder>("RAIZ");
    auto sub = std::make_shared<Folder>("Tareas_Sebastian");

    sub->add(std::make_shared<File>("Ej1_Singleton.cpp"));
    sub->add(std::make_shared<File>("Ej2_Observer.cpp"));

    root->add(sub);
    root->add(std::make_shared<File>("README.md"));

    root->mostrar(0); // Aquí estaba el error, ya tiene el 0
    return 0;
}