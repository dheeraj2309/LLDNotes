# Problems faced when not following design principles
* Maintainability
* Readability
* Debugging

> Acryonym for Design Principles : **SOLID**

1) S - Single Responsibility Principle (SRP)
2) O - Open Close Principle (OCP)
3) L - Liskov Substituion Principle (LSP)
4) I - Interface Segration Principle (ISP)
5) D - Dependency Inversion Principle (DIP)


## S - Single Responsibility Principle (SRP)
A class should have only one reason to change or should perform only one thing
SRP asks - "who would ask for this to change?"  
Think of as all the methods in the class shall have one reason  to change  
if a method exists in a class, which team of group of people would ask you to change it in future?  
Example:
This class breaks SRP
```c++
class UserService {
public:
    void registerUser(string email, string password) {
        // 1. check the password is at least 8 characters
        // 2. save the user to the database
        // 3. send a welcome email
    }
};
```
The different ways this can change:
1. there can be more data for a user to register more data arguments for the function
2. saving the user to databse involves the ORM calls that might change in future -> database team
3. welcome mail format can change -> marketing team
4. in future more strict policy of chosing a password -> security team

After breaking down of classes and assigning them one responsibility:
```c++
struct User {                 // your point 1: new fields go here,
    string email;             // so the function signature stays the same
    string password;
};

class UserService {
    PasswordValidator& validator;
    UserRepository& repo;
    WelcomeMailer& mailer;
public:
    UserService(PasswordValidator& v, UserRepository& r, WelcomeMailer& m)
        : validator(v), repo(r), mailer(m) {}

    bool registerUser(const User& user) {
        if (!validator.isValid(user.password)) return false;
        repo.save(user);      // a real app stores a hash, never the plain password
        mailer.send(user);
        return true;
    }
};
```
> Wait , UserService still does three same things? NO , now it assigns work to their specific workers becoming a class with one responsibility -> managing userService

## O - Open Close Principle (OCP)
A class should be open for extension but should be closed for modification
* Open for extension: you can add new behavior.
* Closed for modification: you do it without editing the existing, tested code.

> "Your code should be open for adding new features, but closed for editing old, working code."

here example , here the OCP is violated because just to add new Payment methods in future , i would have to change the existing class
```c++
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
```
Also here SRP is violated  

```c++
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
```
here we tackled that payment integration problem, now just to add new Payment method ,we just give the method name to the subscription and payment takes place, subscritpion or any other class does not change to meet the new requirement


## L - Liskov Subsitution Principle(LSP)
> Liskov Substitution: you should be able to use any child in place of its parent, and the code using it should still work correctly.
> subclass should be substitutable  for their base class
The child classes shall follow the same PROMISE that parent class offered.
example:
```c++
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

void letItFly(Bird &b){ b.fly();}
```
Here the `letItFly` function expects the Bird object and the bird class promises the method of fly, but the promise brakes when the Penguin object is passed as it violated the promise made by Bird class,(it throws the runtime error when asked to fly crashing the program while running)

### Signs that L is broken
* A child throws or does nothing in a function the parent says will work.
* A child returns something the caller never expected, like a negative price.
* The caller needs to check which child it has before using it.

We fix the principle by separating the promises made by classes, we common thing , every bird eats in the base class

```c++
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
```
We separate the promises bcz multiple children cannot keep it  
So how do we split, what if we add Swimming promise, Duck is a bird and Swims, whereas Penguins swims and Sparrow Flys  
So do we make now `class flyingandSwimmingBird`? Every new ability multiplies the classes.

>Make each ability its own small promise, and let each bird pick the ones it can keep:

```c++
class Bird {
public:
    void eat() { cout << "Eating\n"; }
    virtual ~Bird() = default;
};

class Flyable {
public:
    virtual void fly() = 0;
    virtual ~Flyable() = default;
};

class Swimmable {
public:
    virtual void swim() = 0;
    virtual ~Swimmable() = default;
};

class Sparrow : public Bird, public Flyable   { public: void fly() override {} };
class Penguin : public Bird, public Swimmable { public: void swim() override {} };
class Duck    : public Bird, public Flyable, public Swimmable {
public:
    void fly() override {}
    void swim() override {}
};
```