#include <iostream>
using namespace std;

template<typename T>
class Shared_ptr{
    private:
        T* ptr;
        int * ref_count;
        void increment_ref(){
            if(ref_count){
                (*ref_count)++;
            }
        }
        void decrement_ref(){
            if(ref_count){
                (*ref_count)--;
                if((*ref_count) == 0){
                    delete ptr;
                    delete ref_count;
                }
            }
        }
    public:
        explicit Shared_ptr(T* ptr=nullptr):ptr{ptr}, ref_count{nullptr}{
            if(ptr){
                ref_count=new int(1);
            }
        }
        Shared_ptr(const Shared_ptr& other){
            ptr = other.ptr;
            ref_count = other.ref_count;
            increment_ref();
        }
        Shared_ptr(Shared_ptr&& other) noexcept{
            ptr = other.ptr;
            ref_count = other.ref_count;

            other.ptr = nullptr;
            other.ref_count = nullptr; 
        }
        // Shared_ptr& operator=(const Shared_ptr& other){
        //     if(this != &other){
        //         decrement_ref();
        //         ptr = other.ptr;
        //         ref_count = other.ref_count;
        //         increment_ref();
        //     }
        //     return *this;
        // }
        // Shared_ptr& operator=(Shared_ptr&& other) noexcept{
        //     if(this != &other){
        //         decrement_ref();
        //         ptr = other.ptr;
        //         ref_count = other.ref_count;

        //         other.ptr = nullptr;
        //         other.ref_count = nullptr; 
        //     }
        //     return *this;
        // }
        Shared_ptr& operator=(Shared_ptr other){
            std::swap(ptr, other.ptr);
            std::swap(ref_count, other.ref_count);
            return *this;
        }
        T* operator->(){
            return ptr;
        }
        T& operator *(){
            return *ptr;
        }
        const T* operator->() const {
            return ptr;
        }
        const T& operator *() const {
            return *ptr;
        }
        T* get() const {
            return ptr;
        }
        int use_count() const{
            return ref_count?*ref_count:0;
        }
        void reset(T* new_ptr=nullptr){
            decrement_ref();
            ptr = new_ptr;
            if(new_ptr){
                ref_count = new int(1);
            }else{
                ref_count = nullptr;
            }
        }
        ~Shared_ptr(){
            decrement_ref();
        }

};