#include <iostream>
#include <thread>
using namespace std;

template<typename T>
class ThreadSafeStack{
    private:
    stack<T> stk;
    mutex mtx;
    public:
    ThreadSafeStack(){}
    void push(const T& ele){
        unique_lock<mutex> ul(mtx);
        stk.push(ele);

    }
    bool pop(T& popValue){
        unique_lock<mutex> ul(mtx);
        if(stk.empty()){
            return false;
        }
        popValue = stk.top();
        stk.pop();
        return true;
    }
};

int main(){
    ThreadSafeStack<int> stack;
    thread t1([&](){
        for(int i=0;i<10;i++){
            stack.push(i);
            cout<<"Pushed ele: "<<i<<endl;
        }
    });
    thread t2([&](){
        for(int i=0;i<10;i++){
            int ele;
            if(stack.pop(ele))
                cout<<"Popped ele: "<<ele<<endl;
        }
    });
    t1.join();
    t2.join();

}