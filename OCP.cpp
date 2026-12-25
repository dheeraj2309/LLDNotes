#include <bits/stdc++.h>
using namespace std;

class Subscription{
    public:
    string user;
    int amount;
    Subscription(string user,int amt): user(user),amount(amt){};
    void acceptUPIPayment(){
        cout << "Payment is done using UPI" << endl;
    }
    void acceptNetBanking(){
        cout << "Payment is done using netBanking" << endl;
    }
    void acceptCreditCard(){
        cout << "Payment is done using credit card" << endl;
    }

};

class PaymentMethod{
    public:
    virtual void pay(int amt) = 0;
    virtual ~PaymentMethod() = default;
};

class UPIPayment : public PaymentMethod{
    public:
    void pay(int amt) override{
        cout << "Paying using UPI paymentMethod Interface, Amount : " << amt << endl;
    }
};

class NetBanking : public PaymentMethod{
    public:
    void pay(int amt) override{
        cout << "Paying using NetBanking paymentMethod Interface, Amount : " << amt << endl;
    }
};

class CreditCard : public PaymentMethod{
    public:
    void pay(int amt) override{
        cout << "Paying using CreditCard paymentMethod Interface, Amount : " << amt << endl;
    }
};

class Subscription{
    string user;
    int amount;
    public:
    Subscription(string user,int amt): user(user),amount(amt){};
    void makePayment(PaymentMethod &p){
        p.pay(amount);
    }
};

int main(){
    
    return 0;
}