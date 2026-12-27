#include <iostream>
using namespace std;

class Employee{
    public:
    virtual void writeCode() = 0;
    virtual void testCode() = 0;
    virtual void manageTeam() = 0;
    virtual ~Employee() = default;
};

class manage{
    public:
    virtual void manageTeam() = 0;
    virtual ~manage() =  default;
};

class test{
    public:
    virtual void testCode() = 0;
    virtual ~test() = default;
};

class write{
    public:
    virtual void writeCode() = 0;
    virtual ~write() = default;
};

class Developer : public write,public test{
    public:
    void writeCode() override{
        cout << "dev writing code" << endl;
    }
    void testCode() override{
        cout << "dev testing code" << endl;
    }
};

class Tester: public test{
    public:
    void testCode() override{
        cout << "tester testing code" << endl;
    }
};

class Manager : public manage{
    public:
    void manageTeam() override{
        cout << "manager managing team" << endl;
    }
};

int main(){
    
    return 0;
}