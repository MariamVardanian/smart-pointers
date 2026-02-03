#include <iostream>
#include <memory>
#include "unique_pointer.h"

template<typename T>
class myDeleter{
public:
    void operator()(T* p){
        std::cout << "Deleting memory via myDeleter functor " << std::endl;
        delete p;
        p = nullptr;
    }

};

template <typename T>
std::ostream& operator<<(std::ostream& out, const myDeleter<T>&) {
    out << "this is object of type myDeleter" << std::endl;
    return out;
}

int main()
{
    myPtr::unique_ptr<int, myDeleter<int>> p = new int(12);
    std::cout << *p << std::endl;

    myPtr::unique_ptr<int, myDeleter<int>> p2;
    if(!p2){
        std::cout << "p2 is nullptr " << std::endl;
    }
    p2 = myPtr::unique_ptr<int, myDeleter<int>>(new int (10));
    std::cout << *p2 << std::endl;

    p.swap(p2);
    std::cout << *p << " " << *p2 << std::endl;

    p.release();
    if(!p){
        std::cout << "release works fine lol" << std::endl;
    }

    myPtr::unique_ptr<int, myDeleter<int>> p3 = new int(44);
    int* raw = p3.get();
    std::cout << *raw << " " << *p3 << std::endl; //same
    std::cout << p3.get_deleter() << std::endl;

    
    
    
    return 0;    
}