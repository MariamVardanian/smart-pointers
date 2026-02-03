#include <iostream>
namespace myPtr {
template <typename T>
shared_ptr<T>::shared_ptr()
    : m_ptr{nullptr}
    {
        std::cout << "default ctor" << std::endl;
    }    

template <typename T>
shared_ptr<T>::shared_ptr(T* ptr)
    : m_ptr{ptr}
    , m_cb{new ControlBlock{1, 0}} 
    {
        std::cout << "param ctor" << std::endl;
    } 

template <typename T>
shared_ptr<T>::shared_ptr(const shared_ptr& other)
    : m_ptr{other.m_ptr}
    , m_cb{other.m_cb}
    {
        m_cb->shared_counter++;
        std::cout << "copy ctor" << std::endl;
    }

template<typename T>
shared_ptr<T>::shared_ptr(shared_ptr&& temp)
    : m_ptr{temp.m_ptr}
    , m_cb{temp.m_cb}
    {
        temp.m_ptr = nullptr;
        temp.m_cb = nullptr;
        std::cout << "move ctor" << std::endl;
    }

template<typename T>
T& shared_ptr<T>::operator*(){
    std::cout << "operator*" << std::endl;
    return *m_ptr;
}

template<typename T>
void shared_ptr<T>::print_count(){
    std::cout << "Reference count: " << m_cb->shared_counter << std::endl;
    std::cout << "Weak count: " << m_cb->weak_counter << std::endl;
}

template<typename T>
shared_ptr<T>& shared_ptr<T>::operator=(const shared_ptr& other){
    if(this == &other){
        return *this;
    }

    if(this->m_cb->shared_counter == 1){
        delete m_ptr;
        this->m_ptr = other.m_ptr;
        if(m_cb->weak_counter == 0){
            delete m_cb;
        }
        m_cb = other.m_cb;
        other.m_cb->shared_counter++;
    }

    else{ 
        this->m_ptr = other.m_ptr;
        this->m_cb->shared_counter--;
        this->m_cb = other.m_cb;
        other.m_cb->shared_counter++;
    }

    std::cout << "operator= lvalue" << std::endl;
    return *this;
}

template<typename T>
shared_ptr<T>& shared_ptr<T>::operator=(shared_ptr&& other){
    if(this->m_cb->shared_counter == 1){
        delete m_ptr;
        this->m_ptr = other.m_ptr;
        if(m_cb->weak_counter == 0){
            delete m_cb;
        }
        m_cb = other.m_cb;
        other.m_cb->shared_counter++;
    }

    else{ 
        this->m_ptr = other.m_ptr;
        this->m_cb->shared_counter--;
        this->m_cb = other.m_cb;
        other.m_cb->shared_counter++;
    }

    other.m_cb = nullptr;
    other.m_ptr = nullptr;

    std::cout << "operator= move" << std::endl;
    return *this;               
}

template<typename T>
T* shared_ptr<T>::get(){
    std::cout << "get" << std::endl;
    return m_ptr;
}

template<typename T>
bool shared_ptr<T>::operator==(const shared_ptr& other){
    if(m_cb == other.m_cb){
        return true;
    }
    std::cout << "operator==" << std::endl;
    return false;
}

template<typename T>
shared_ptr<T>::~shared_ptr(){
    if(m_cb != nullptr){
        if(m_cb->shared_counter == 1){
            if(m_cb->weak_counter == 0){
                delete m_cb;
                m_cb = nullptr;
            }
            delete m_ptr;
            m_ptr = nullptr;
        }
        if(m_cb != nullptr){
        --m_cb->shared_counter;
        }
    }
    std::cout << "dtor" << std::endl;
}

}

