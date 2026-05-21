#ifndef POINTERWRAPPER_H
#define POINTERWRAPPER_H

#include <utility>
#include <iostream>

template<typename T>
class PointerWrapper {
private:
    T* ptr;  

public:
    

    

    PointerWrapper() : ptr(nullptr) {}

    

    explicit PointerWrapper(T* p) : ptr(p) {}

    

    ~PointerWrapper(){
    delete ptr;
    }

    

    

    PointerWrapper(const PointerWrapper& other) = delete;

    

    PointerWrapper& operator=(const PointerWrapper& other) = delete;

    

    

    PointerWrapper(PointerWrapper&& other) noexcept {
        ptr=other.ptr;
        other.ptr=nullptr;
    }

    

    PointerWrapper& operator=(PointerWrapper&& other) noexcept {
        if(this==&other){
        return *this;
        }
        delete ptr;
        ptr=other.ptr;
        other.ptr=nullptr;
        return *this;
    }

    

    

    T& operator*() const {
        return *ptr;
    };

    

    T* operator->() const {
        return ptr;
    }

    

    T* get() const {
        return ptr; 
    }

    

    

    T* release() {
        T* new_pointer = ptr;
        ptr=nullptr;
        return new_pointer;
    }

    

    void reset(T* new_ptr = nullptr) {
        delete ptr;
        ptr=new_ptr;
    }

    

    

    explicit operator bool() const {
        if(ptr==nullptr){
        return false; 
        }
        else{
            return true;
        }

    }

    

    void swap(PointerWrapper& other) noexcept {
        std::swap(ptr, other.ptr);
    }
};

template<typename T, typename... Args>
PointerWrapper<T> make_pointer_wrapper(Args&&... args) {
    return PointerWrapper<T>(new T(std::forward<Args>(args)...));
}

template<typename T>
void swap(PointerWrapper<T>& lhs, PointerWrapper<T>& rhs) noexcept {
    
    
    
    lhs.swap(rhs);
}

#endif 