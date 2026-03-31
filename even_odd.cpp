#include<iostream>
#include <thread>
using namespace std;

int curr;
int ei;
mutex mtx;
condition_variable cv;

void even(){
    while(true){
        unique_lock<mutex> ul(mtx);
        cv.wait(ul, [](){ return curr%2==0 || curr > ei;});
        if(curr > ei){
            return;
        }
        cout<<"Even "<<curr++<<endl;
        ul.unlock();
        cv.notify_one();
    }
}

void odd(){
    while(true){
        unique_lock<mutex> ul(mtx);
        cv.wait(ul, [](){ return curr%2==1 || curr > ei;});
        if(curr > ei){
            return;
        }
        cout<<"Odd "<<curr++<<endl;
        ul.unlock();
        cv.notify_one();
    }
}

int main(){
    int si = 4;
    ei = 35;
    curr = si;
    thread t1(even);
    thread t2(odd);
    if(t1.joinable()){
        t1.join();
    }
    if(t2.joinable()){
        t2.join();
    }
}