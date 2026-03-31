#include <iostream>
using namespace std;

template<typename T>
class Unique_ptr{
    private:
        T* ptr;
    public:
        explicit Unique_ptr(T* other):ptr{other}{}
        Unique_ptr(const Unique_ptr& other) = delete;
        Unique_ptr(Unique_ptr&& other) noexcept{
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        Unique_ptr& operator=(const Unique_ptr& other)=delete;
        Unique_ptr& operator=(Unique_ptr&& other) noexcept{
            if(this != &other){
                delete ptr;
                ptr = other.ptr;
                other.ptr = nullptr;
            }
            return *this;
        }
        T& operator*() const{
            return *ptr;
        }

        T* operator->() const{
            return ptr;
        }
        T* get() const{
            return ptr;
        }
        void reset(T* other=nullptr){
            delete ptr;
            ptr = other;
        }
        T* release(){
            T* temp = ptr;
            ptr = nullptr;
            return temp;
        }
        ~Unique_ptr(){
            delete ptr;
        }
};

int main(){
    Unique_ptr<int> ptr(new int(10));
    Unique_ptr<int> ptr2{std::move(ptr)};

    ptr=std::move(ptr2);

}

