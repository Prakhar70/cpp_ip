#include <iostream>
using namespace std;

class Server{
    private:
        Server()=default;
        Server(const Server& other)=delete;
        Server(Server&& other)=delete;
        Server& operator=(const Server& other)=delete;
        Server& operator=(Server&& other)=delete;
    public:
        static Server& getInstance(){
            static Server instance;
            return instance;
        }
};

class Server{
    private:
        static Server* instance;
        static mutex mtx;
        Server()=default;
        ~Server()=default;

        Server(const Server& other)=delete;
        Server(Server&& other)=delete;
        Server& operator=(const Server& other)=delete;
        Server& operator=(Server&& other)=delete;

    public:
        static Server* getInstance(){
            if(instance==nullptr){
                lock_guard<mutex> lock(mtx);
                if(instance==nullptr){
                    instance = new Server();
                }
            }
            return instance;
        }
        static void destroyInstance() {
            std::lock_guard<std::mutex> lock(mtx);
            delete instance;
            instance = nullptr;
        }
};

Server* Server::instance = nullptr;
mutex Server::mtx;