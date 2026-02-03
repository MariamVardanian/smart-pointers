#ifndef SHARED_PTR_H
#define SHARED_PTR_H

namespace myPtr{
template <typename T>
class shared_ptr{
public:
    shared_ptr();
    shared_ptr(T*);   
    shared_ptr(const shared_ptr& other);
    shared_ptr(shared_ptr&& r_other);
    T& operator*();
    void print_count();
    shared_ptr& operator=(const shared_ptr& other);
    shared_ptr& operator=(shared_ptr&& other); 
    T* get();
    bool operator==(const shared_ptr& other);
    ~shared_ptr();
private:
    struct ControlBlock {
        int shared_counter = 0;
        int weak_counter = 0;
    };

    T* m_ptr;
    ControlBlock* m_cb;    
};

}
#include "shared_ptr.impl.h"
#endif //SHARED_PTR_H