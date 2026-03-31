#include <iostream>
using namespace std;

class LRU{
    private:
    struct Node{
        int key;
        int value;
        Node * prev;
        Node * next;
        Node(int key,int value):key{key}, value{value}, prev{nullptr}, next{nullptr}{}
    };

    unordered_map<int, Node*> cache;
    Node* head;
    Node* tail;
    int cap;

    void removeNode(Node* node){
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertAtFirst(Node* node){
        Node* temp = head->next;
        head->next = node;
        node->prev = head;
        node->next = temp;
        temp->prev = node;

    }

    public:
    LRU(int cap):cap{cap}{
        head = new Node(-1,-1);
        tail = new Node(-1,-1);
        head->next = tail;
        tail->prev = head;
    }

    int get(int key){
        if(cache.find(key) == cache.end()){//not found
            return -1;
        }
        Node * node = cache[key];
        removeNode(node);
        insertAtFirst(node);
        return node->value;
    }

    void put(int key , int value){
        if(cap == 0){
            return;
        }
        if(cache.find(key) != cache.end()){// found
            Node * node = cache[key];
            node->value = value;
            removeNode(node);
            insertAtFirst(node);
            return;
        }
        if(cache.size()==cap){
            Node * rNode = tail->prev;
            removeNode(rNode);
            cache.erase(rNode->key);
            delete rNode;
        }
        Node * nn = new Node(key, value);
        insertAtFirst(nn);
        cache[key]=nn;
    }
    ~LRU(){
        Node* curr = head;
        while(curr!=nullptr){
            Node* temp = curr->next;
            delete curr;
            curr = temp;
        }
    }
};