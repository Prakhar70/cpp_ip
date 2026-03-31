#include <iostream>
using namespace std;

class String{
    private:
        char* res;
        size_t size;
    public:

        String():res{new char[1]{0}},size{0}{}

        String(const char* other){
            size = other!=nullptr?strlen(other):0;
            res = new char[size+1];
            res[0]='\0';
            if(size){
                strcpy(res, other);
            }   
        }

        String(const String& other){
            size = other.size;
            res = new char[size+1];
            res[0]='\0';
            if(size){
                strcpy(res, other.res);
            }
        }

        String(String&& other) noexcept{
            res = other.res;
            size = other.size;
            other.res = nullptr;
            other.size = 0;
        }

        // String& operator=(const String& other){
        //     if(this != &other){
        //         delete[] res;
        //         size = other.size;
        //         res = new char[size+1];
        //         res[0]='\0';
        //         if(size){
        //             strcpy(res, other.res);
        //         }
        //     }
        //     return *this;
        // }

        String& operator=(String other){
            std::swap(res, other.res);
            std::swap(size, other.size);
            return *this;
        }
        // String& operator=(String&& other) noexcept{
        //     if(this != &other){
        //         delete[] res;
        //         res = other.res;
        //         size = other.size;
        //         other.res = nullptr;
        //         other.size = 0;
        //     }
        //     return *this;
        // }
        char& operator[](size_t idx){
            if(idx>=size){
                throw out_of_range("Out of range");
            }
            return res[idx];
        }
        const char& operator[](size_t idx) const{
            if(idx>=size){
                throw out_of_range("Out of range");
            }
            return res[idx];
        }
        
        ~String(){
            delete[] res;
        }

        friend ostream& operator<<(ostream& out, const String& str);
        friend istream& operator>>(istream& in, String& str);
        
};

ostream& operator<<(ostream& out, const String& str){
    if(str.res){
        out<<str.res;
    }
    return out;
}

// istream& operator>>(istream& in, String& str){
//     string temp;
//     in>>temp;

//     delete[] str.res;

//     str.size = temp.size();
//     str.res = new char[str.size + 1];
//     str.res[0]='\0';
//     if(str.size)
//         strcpy(str.res, temp.c_str());

//     return in;
// }

istream& operator>>(istream& in, String& str){
    string temp;
    in>>temp;
    String tmp(temp.c_str());
    std::swap(str.res, tmp.res);
    std::swap(str.size, tmp.size);

    return in;
}

int main(){
    String str1("Prakhar");//ctor
    String str2(str1);//copy ctor
    String str3(std::move(str2));//move copy ctor
    String str4;
    
    str2 = "Agarwal";//move assignment operator
    str3 = str2;//copy assignment operator
    str4 = std::move(str3);//move assignment operator
    cout<<str4<<endl;
    cin>>str1;
}