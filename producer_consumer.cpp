#include <iostream>
#include <thread>
using namespace std;

const int BUFFER_SIZE=5;
queue<int> que;
mutex mtx;
condition_variable cv;
bool stop = false;

void producer(){
    for(int i=0;i<20;i++){
        unique_lock<mutex> ul(mtx);
        cv.wait(ul, [](){ return que.size() < BUFFER_SIZE;});
        cout<<"PRODUCED "<<i<<endl;
        que.push(i);
        ul.unlock();
        cv.notify_one();
    }
    {
        lock_guard<mutex> guard(mtx);
        stop = true;
    }

}
void consumer(){
    while(true){
        unique_lock<mutex> ul(mtx);
        cv.wait(ul, [](){ return (!que.empty() || stop) ;});
        if(que.empty() && stop){
            return;
        }
        cout<<"CONSUMED "<<que.front()<<endl;
        que.pop();
        ul.unlock();
        cv.notify_all();
    }

}

int main(){
    thread t1(producer);
    thread t2(consumer);
    if(t1.joinable()){
        t1.join();
    }
    if(t2.joinable()){
        t2.join();
    }
}