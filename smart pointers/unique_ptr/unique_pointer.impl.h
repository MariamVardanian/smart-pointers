

namespace myPtr {

template<typename T, typename Deleter>
unique_ptr<T, Deleter>::unique_ptr()
    : m_ptr{nullptr}
    {
        std::cout << "unique_ptr()" << std::endl;
    }
   
template<typename T, typename Deleter>
unique_ptr<T, Deleter>::unique_ptr(pointer p)
    : m_ptr{p}
    {
        std::cout << "unique_ptr(pointer p)" << std::endl;
    }

template<typename T, typename Deleter>
unique_ptr<T, Deleter>::unique_ptr(unique_ptr&& other)
    :m_ptr{other.m_ptr}
    {
        other.m_ptr = nullptr;
        std::cout << "unique_ptr(unique_ptr&& other)" << std::endl;
    }

template <typename T, typename Deleter>
unique_ptr<T, Deleter>::~unique_ptr(){
    if(m_ptr){
        m_deleter(m_ptr);
    }

    std::cout << "~unique_ptr()" << std::endl;
}

template <typename T, typename Deleter>
T* unique_ptr<T, Deleter>::release(){
    T* tmp = m_ptr;
    m_ptr = nullptr;
    return tmp;
} 

template<typename T, typename Deleter>
void unique_ptr<T, Deleter>::swap(unique_ptr& other){
    T* temp = m_ptr;
    m_ptr = other.m_ptr;
    other.m_ptr = temp;

    Deleter temp_del = m_deleter;
    m_deleter = other.m_deleter;
    other.m_deleter = temp_del;

}

template<typename T, typename Deleter>
T* unique_ptr<T, Deleter>::get() const{
    return m_ptr;
}

template<typename T, typename Deleter>
Deleter& unique_ptr<T, Deleter>::get_deleter(){
    return m_deleter;
}

template <typename T, typename Deleter>
unique_ptr<T, Deleter>::operator bool() const {
    return m_ptr != nullptr;
}

template <typename T, typename Deleter>
T& unique_ptr<T, Deleter>::operator*() {
    return *m_ptr;
}

template <typename T, typename Deleter>
unique_ptr<T, Deleter>& unique_ptr<T, Deleter>::operator=(unique_ptr&& other){
    if(this != &other){
        m_ptr = other.m_ptr;
        other.m_ptr = nullptr;
    }

    std::cout << "operator=(unique_ptr&& other)" << std::endl;
    return *this;
}
    

} // namespace myPtr