#include <bits/stdc++.h>
using namespace std;

class Restaurant{
    public:
    int tableNumber;
    void ProcessOrder(vector<string> items){
        // create bill and apply discounts
        // Prepare food
        // reservation
        // serve food
        // clean table
    }
};
class Restaurant{
    public:
    int tableNumber;
    Billing *b;
    Chef *c;
    Service *s;
    Maintenance *m;
    void ProcessOrder(vector<string> items){
        b->createBill(items,tableNumber);
        c->makeFood(items);
        s->serve(items,tableNumber);
        m->maintain(tableNumber);
    }

};
class Reservation{
    public:
    void makeReservation();

};
class Billing{
    public:
    void createBill(vector<string> &items,int tableNumber);
};

class Chef{
    public:
    void makeFood(vector<string> & items);
};

class Service{
    public:
    void serve(vector<string> &items,int tableNumber);
};

class Maintenance{
    public:
    void maintain(int tableNumber);
};



int main(){
    
    return 0;
}