#include <iostream>
#include <thread>
using namespace std;

class threadpool{
    private:
        int cnt;
        condition_variable cv;
        mutex mtx;
        vector<thread> workers;
        queue<function<void()>>tasks;
        bool stop;
    public:
        threadpool(int n):cnt{n},stop{false}{
            workers.emplace_back([this](){
                while(true){
                    function<void()> task;
                    {
                        unique_lock<mutex> ul(mtx);
                        cv.wait(ul, [this](){
                            return !tasks.empty() || stop;
                        });
                        if(tasks.empty() && stop){
                            break;
                        }
                        task = std::move(tasks.front());
                        ul.unlock();
                        cv.notify_all();
                    }
                    task();
                }
            });
        }
        void enqueue(function<void()> task){
            {
                unique_lock<mutex> ul{mtx};
                if(stop){ return; }
                tasks.push(task);
                ul.unlock();
                cv.notify_all();
            }
        }
        ~threadpool(){
            {
                lock_guard<mutex> lock(mtx);
                stop = true;
            }
            cv.notify_all();
            for(auto& th:workers){
                if(th.joinable()){
                    th.join();
                }
            }
        }

};