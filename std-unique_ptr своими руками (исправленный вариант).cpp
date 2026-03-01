#include <iostream>
#include <string>
#include <stdexcept>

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
        if (ptr_ == nullptr) {
            throw std::runtime_error("Dereferencing null UniquePtr");
        }
        return *ptr_;
    }


    T* operator->() const {
        if (ptr_ == nullptr) {
            throw std::runtime_error("Dereferencing null UniquePtr");
        }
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



class Resource {
public:
    std::string name;
    Resource(const std::string& n) : name(n) {
        std::cout << "Constructor: " << name << std::endl;
    }
    ~Resource() {
        std::cout << "Destructor: " << name << std::endl;
    }
    void hello() const {
        std::cout << "Hello from " << name << std::endl;
    }
};

int main() {
    std::cout << "=== Создание ===" << std::endl;
    UniquePtr<Resource> ptr1(new Resource("Object_A"));

    std::cout << "\n=== Оператор * ===" << std::endl;
    std::cout << "Name: " << (*ptr1).name << std::endl;

    std::cout << "\n=== Оператор -> ===" << std::endl;
    ptr1->hello();

    std::cout << "\n=== Release ===" << std::endl;
    Resource* raw = ptr1.release();
    std::cout << "ptr1 is null: " << (!ptr1 ? "yes" : "no") << std::endl;

    std::cout << "\n=== Проверка nullptr после release ===" << std::endl;
    try {
        (*ptr1).hello();
    } catch (const std::runtime_error& e) {
        std::cout << "Исключение поймано: " << e.what() << std::endl;
    }

    try {
        ptr1->hello();
    } catch (const std::runtime_error& e) {
        std::cout << "Исключение поймано: " << e.what() << std::endl;
    }

    delete raw;

    std::cout << "\n=== Перемещение ===" << std::endl;
    UniquePtr<Resource> ptr2(new Resource("Object_B"));
    UniquePtr<Resource> ptr3 = std::move(ptr2);
    std::cout << "ptr2 is null: " << (!ptr2 ? "yes" : "no") << std::endl;
    std::cout << "ptr3 name: " << ptr3->name << std::endl;

    std::cout << "\n=== Автоматическое удаление ===" << std::endl;

    return 0;
}
