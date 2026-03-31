#include <iostream>
using namespace std;

template<typename T>
class Vector{
    private:
    T* res;
    size_t size;
    size_t cap;
    public:

    Vector(size_t cap=1):size{0},cap{cap}{
        res = new T[cap];
    }

    Vector(const Vector& other){
        size = other.size;
        cap = other.cap;
        res = new T[cap];
        for(size_t i=0;i<size;i++){
            res[i]=other.res[i];
        }
    }

    Vector(Vector&& other) noexcept {
        size = other.size;
        cap = other.cap;
        res = other.res;

        other.res = nullptr;
        other.size = 0;
        other.cap = 0;
    }
    Vector& operator=(Vector other){
        std::swap(other.res, res);
        std::swap(other.size, size);
        std::swap(other.cap, cap);
        return *this;
    }
    // Vector& operator=(const Vector& other){
    //     if(this!=&other){
    //         delete[] res;
    //         size = other.size;
    //         cap = other.cap;
    //         res = new T[cap];
    //         for(int i=0;i<size;i++){
    //             res[i]=other.res[i];
    //         }
    //     }
    //     return *this;
    // }
    // Vector& operator=(Vector&& other) noexcept{
    //     if(this!=&other){

    //         delete[] res;
    //         size = other.size;
    //         cap = other.cap;
    //         res = other.res;

    //         other.res = nullptr;
    //         other.size = 0;
    //         other.cap = 0;
    //     }
    // }
    T& operator[](size_t idx){
        if(idx >= size){
            throw out_of_range("out of range");
        }
        return res[idx];
    }
    const T& operator[](size_t idx) const{
        if(idx >= size){
            throw out_of_range("out of range");
        }
        return res[idx];
    }
    void push_back(const T& ele){
        if(size == cap){
            size_t new_cap = (cap == 0)?1:cap*2;
            T* new_res = new T[new_cap];

            for(size_t i=0;i<size;i++){
                new_res[i]=std::move(res[i]);
            }

            delete[] res;
            res = new_res;
            cap = new_cap;
        }
        res[size++]=ele;
    }
    void push_back(T&& ele){
        if(size == cap){
            size_t new_cap = (cap == 0)?1:cap*2;
            T* new_res = new T[new_cap];

            for(size_t i=0;i<size;i++){
                new_res[i]=std::move(res[i]);
            }

            delete[] res;
            res = new_res;
            cap = new_cap;
        }
        res[size++]=std::move(ele);
    }

    ~Vector(){
        delete[] res;
    }
};

int main(){
    Vector<int> vec(10);
    vec.push_back(10);
    vec.push_back(20);

    // vec.emplace_back(10);
    // vec = {1,2,3,5};
    // Vector<int> vec3 = {1,2,3};

    vec[1]=12;
    cout<<vec[1];
    
    Vector<int> vec2(vec);
    vec2 = vec;
    Vector<int> vec3(std::move(vec));
    vec3 = std::move(vec);

}

//TODOs
//  emplaße_back() (important jump)
//  iterators (begin/end)
//  placement new version (final boss)