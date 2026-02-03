#ifndef UNIQUE_POINTER_H
#define UNIQUE_POINTER_H

namespace myPtr{

template <typename T, typename Deleter>    
class unique_ptr {
public:
    using pointer = T*;
    using element_type = T;

    //ctors
    unique_ptr();
    unique_ptr(pointer p);
    unique_ptr(unique_ptr&& other);
    unique_ptr(const unique_ptr&) = delete;

    //copy-asignment, move-asignment
    unique_ptr& operator=(const unique_ptr&) = delete;
    unique_ptr& operator=(unique_ptr&& other);

    //dtor
    ~unique_ptr();

    //member-functions
    pointer release();
    void swap(unique_ptr& other);
    pointer get() const;
    Deleter& get_deleter();
    operator bool() const;
    element_type& operator*();


private:
    T* m_ptr;
    Deleter m_deleter;

};

} //namespace myPtr

#include "unique_pointer.impl.h"
#endif //UNIQUE_POINTER_H