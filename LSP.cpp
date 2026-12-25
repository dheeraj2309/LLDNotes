#include <bits/stdc++.h>
using namespace std;

class Bird{
    public:
    virtual void eat() { cout << "Bird is eating" << endl;}
    virtual void fly() = 0;
    virtual ~Bird() = default;
};

class Sparrow : public Bird{
    public:
    void eat() override{
        cout << "Sparrow is eating" << endl;
    }
    void fly(){
        cout << "Sparrow is flying" << endl;
    }
};

class Penguin : public Bird{
    public:
    void eat() override{
        cout << "Penguin is eating" << endl;
    }
    void fly() override{
        throw runtime_error(" bsdk Penguins cannot fly");
    }
};
class Bird{
    public:
    virtual void eat() { cout << "Bird is eating" << endl;}
    virtual ~Bird() = default;
};

class FlyingBird : public Bird{
    public:
    virtual void fly() {cout << "flying" << endl;}
    virtual ~FlyingBird() = default;
};

class Sparrow : public FlyingBird{
    public:
    void eat() override{
        cout << "Sparrow is eating" << endl;
    }
    void fly(){
        cout << "Sparrow is flying" << endl;
    }
};

class Penguin : public Bird{
    public:
    void eat() override{
        cout << "Penguin is eating" << endl;
    }
};

int main(){
    Bird *b = new Sparrow();
    b->fly();
    return 0;
}