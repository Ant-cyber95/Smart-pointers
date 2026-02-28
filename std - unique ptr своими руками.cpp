#include <iostream>
#include <string>

template <typename T>
class UniquePtr {
private:
    T* ptr_;

public:

    explicit UniquePtr(T* ptr = nullptr) : ptr_(ptr) {}


    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;


    UniquePtr(UniquePtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (this != &other) {
            delete ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }


    T& operator*() const {
        return *ptr_;
    }

    T* operator->() const {
        return ptr_;
    }


    T* release() {
        T* temp = ptr_;
        ptr_ = nullptr;
        return temp;
    }


    T* get() const {
        return ptr_;
    }


    explicit operator bool() const {
        return ptr_ != nullptr;
    }


    ~UniquePtr() {
        delete ptr_;
    }
};



class Heavy {
public:
    std::string name;
    Heavy(const std::string& n) : name(n) {
        std::cout << "Constructor: " << name << std::endl;
    }
    ~Heavy() {
        std::cout << "Destructor: " << name << std::endl;
    }
    void hello() const {
        std::cout << "Hello from " << name << std::endl;
    }
};

int main() {
    std::cout << "=== Создание ===" << std::endl;
    UniquePtr<Heavy> ptr1(new Heavy("Object_A"));

    std::cout << "\n=== Оператор * ===" << std::endl;
    std::cout << "Name: " << (*ptr1).name << std::endl;

    std::cout << "\n=== Оператор -> ===" << std::endl;
    ptr1->hello();

    std::cout << "\n=== Перемещение ===" << std::endl;
    UniquePtr<Heavy> ptr2 = std::move(ptr1);
    std::cout << "ptr1 is null: " << (!ptr1 ? "yes" : "no") << std::endl;
    std::cout << "ptr2 name: " << ptr2->name << std::endl;

    std::cout << "\n=== Release ===" << std::endl;
    Heavy* raw = ptr2.release();
    std::cout << "ptr2 is null: " << (!ptr2 ? "yes" : "no") << std::endl;
    std::cout << "raw name: " << raw->name << std::endl;
    delete raw;  

    std::cout << "\n=== Копирование запрещено ===" << std::endl;
    std::cout << "// UniquePtr<Heavy> ptr3 = ptr2;  — ошибка компиляции!" << std::endl;
    std::cout << "// ptr3 = ptr2;                   — ошибка компиляции!" << std::endl;

    std::cout << "\n=== Автоматическое удаление ===" << std::endl;
    UniquePtr<Heavy> ptr4(new Heavy("Object_B"));
    std::cout << "Выходим из main..." << std::endl;

    return 0;
}
