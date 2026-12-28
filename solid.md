# Problems faced when not following design principles
* Maintainability
* Readability
* Debugging

> Acronym for Design Principles : **SOLID**

1) S - Single Responsibility Principle (SRP)
2) O - Open Close Principle (OCP)
3) L - Liskov Substitution Principle (LSP)
4) I - Interface Segregation Principle (ISP)
5) D - Dependency Inversion Principle (DIP)


## S - Single Responsibility Principle (SRP)
A class should have only one reason to change or should perform only one job
SRP asks - "who would ask for this to change?"  
Think of as all the methods in the class shall have one reason  to change  
if a method exists in a class, which team or group of people would ask you to change it in future?  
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
2. saving the user to database involves the ORM calls that might change in future -> database team
3. welcome mail format can change -> marketing team
4. in future more strict policy of choosing a password -> security team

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
> Wait , UserService still does three same things? NO , now it assigns work to their specific workers becoming a class with one responsibility -> coordinating userService

> **Interview answer:** "SRP means a class should have only one reason to change. If UserService checks passwords, saves users and sends emails, three different teams can force changes in it. I'd move each job into its own class and let UserService only coordinate the steps."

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
here we tackled that payment integration problem, now just to add new Payment method ,we just give the method name to the subscription and payment takes place, subscription or any other class does not change to meet the new requirement


> **Interview answer:** "OCP means adding new behavior without editing existing, tested code. Instead of a new method in Subscription for every payment type, I'd pass in a PaymentMethod interface, so a new payment type is just a new class."

## L - Liskov Substitution Principle(LSP)
> Liskov Substitution: you should be able to use any child in place of its parent, and the code using it should still work correctly.  

> Subclass should be substitutable  for their base class  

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
    void fly() override{
        cout << "Sparrow is flying" << endl;
    }
};

class Penguin : public Bird{
    public:
    void eat() override{
        cout << "Penguin is eating" << endl;
    }
    void fly() override{
        throw runtime_error("Penguins cannot fly");
    }
};

void letItFly(Bird &b){ b.fly();}
```
Here the `letItFly` function expects the Bird object and the bird class promises the method of fly, but the promise breaks when the Penguin object is passed as it violated the promise made by Bird class,(it throws the runtime error when asked to fly crashing the program while running)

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
    void fly() override{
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
So how do we split, what if we add Swimming promise, Duck is a bird and Swims, whereas Penguins swims and Sparrow Flies  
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
* `Broader` - belongs to parent/root class  
* `Narrow` - belongs to child/derived class  
### Some Rules so that LSP does not break:
1) Signature Rule -  
a) Method Argument Rule:  
The child class overriding the parent class method should have same class/data type or **Broader** class/data type  
> C++ requires the same parameter types to override  

```c++
class Parent{
    public:
    virtual void solve(string s){ /* something */};
    virtual ~Parent() = default;
};
class Child: public Parent{
    public:
    void solve(string s) override{  /* something */}; // here the signature argument has same datatype or broader(parent of string is parent only)
};
```
b) Return Type Rule:  
Suppose Dog 'is-a' Animal Relation, here `Animal` is parent class and `Dog` is child class  
This is known as `Covariance`  
> C++ allows covariance only with pointers or references  
```c++
class Parent{
    public:
    virtual Animal* solve(string s){ /* here return type is suppose Animal */};
    virtual ~Parent() = default;
};
class Child : public Parent{
    public:
    <return_type> solve(string s) override{  /* something */}; 
    // here the return type can be of Animal (equal to parent only) or Dog (equal to derived/sub-class)
    // return type CANNOT be parent of Animal
    // return type can be narrower but not wider
    // for example:
    Dog* solve(string s) override;
};
```
c) Exception Rule  
Suppose a parent class methods throws a exception, so the child class method overriding it can ONLY THROW SAME EXCEPTION or its  
Narrower exception

2) Property Rule -  
a) Class Invariant : 
Suppose a parent class has some invariant Rule that it follows, (we designed it to follow some specific rule that applies on that class), now the child/derived class has the responsibility to follow that parent class Rule or can strengthen it, but it shall not make the invariant weaker

example:
```c++
class BankAccount {              // invariant: balance is never negative
protected:
    int balance = 0;
public:
    void deposit(int amt) { if (amt > 0) balance += amt; }
    virtual void withdraw(int amt) { if (amt > 0 && amt <= balance) balance -= amt; }
    virtual ~BankAccount() = default;
};

class OverdraftAccount : public BankAccount {
public:
    void withdraw(int amt) override { balance -= amt; }   // balance can go negative, invariant breaks
};
```

b) History Constraint
A child must not change an object's state in a way the parent never allowed.  
The question isn't "did the child changed the data members?" but "did the child break what the parent promised about that data?"  
example:
```c++
class Odometer {                 // promise: the reading never goes down
protected:
    int km = 0;
public:
    int read() const { return km; }
    void drive(int d) { if (d > 0) km += d; }
    virtual ~Odometer() = default;
};

class SportsOdometer : public Odometer {
public:
    void driveLap() { km += 5; }     // changes km, but it still only goes up
};

class ResettableOdometer : public Odometer {
public:
    void reset() { km = 0; }         // changes km, and it goes down
};
```
> If a parent class has immutable methods and then child class makes them mutable , then also LSP breaks.


3) Method Rule -  
when a child overrides a method, it must still behave the way callers of the parent's method expect. It's checked with two things:

Precondition: what must be true before you call the method (what it needs from you)
Postcondition: what will be true after it finishes (what it gives you)
example:  
A courier company says: "Give us a parcel up to 10 kg, and we'll deliver it within 5 days."  
* Up to 10 kg → precondition, the customer's side of the deal
* Within 5 days → postcondition, the company's side
```c++
class Courier {
public:
    // Pre:  kg <= 10
    // Post: returns days taken, at most 5
    virtual int deliver(int kg) {
        if (kg > 10) throw invalid_argument("Too heavy");
        return 5;
    }
    virtual ~Courier() = default;
};
```
| Branch | Change | Customer's reaction | Allowed? |
|---|---|---|---|
| Accepts only up to 5 kg | Precondition **stricter** |  "You said 10!" | ❌ |
| Accepts up to 20 kg | Precondition **looser** |  8 kg still works | ✅ |
| Takes 8 days | Postcondition **weaker** |  Misses the birthday | ❌ |
| Takes 2 days | Postcondition **stronger** |  Even better | ✅ |

> **The rule: a child may ask for the same or less, and must give the same or more.**

```
Liskov Substitution
 ├── Signature rule: do the types fit?          → covariance
 ├── Method rule:    does each call behave?     → precondition, postcondition
 └── Property rule:  does the object stay valid → invariant, history constraint
                     over its life?
```

> **Interview answer:** "LSP means a child class should work anywhere its parent is expected. If Bird promises fly(), Penguin breaks it by throwing. I'd move fly() into a separate Flyable interface, so only birds that can fly make that promise. A child can't ask for more or give less than its parent."

## I - Interface Segregation Principle (ISP)
>don't force a class to depend on functions it doesn't need. Prefer several small interfaces over one big one.

>Don't force a class to implement methods it doesn't actually use.

Example:  
```c++
class Employee{
    public:
    virtual void writeCode() = 0;
    virtual void testCode() = 0;
    virtual void manageTeam() = 0;
    virtual ~Employee() = default;
};
```
This is an employee interface, which expects every derivation to implement these three methods
Now there is Developer(writes and Tests code),Tester(only tests), and Manager (only manages)  
All these `Employee` have different promises , so each of these will have to write exceptions to tackle the missing one  
So as a solution we separate the Promises - Testing Code, Managing and Writing Code

```c++
class TeamManager{
    public:
    virtual void manageTeam() = 0;
    virtual ~TeamManager() =  default;
};

class CodeTester{
    public:
    virtual void testCode() = 0;
    virtual ~CodeTester() = default;
};

class CodeWriter{
    public:
    virtual void writeCode() = 0;
    virtual ~CodeWriter() = default;
};

class Developer : public CodeWriter,public CodeTester{
    public:
    void writeCode() override{
        cout << "dev writing code" << endl;
    }
    void testCode() override{
        cout << "dev testing code" << endl;
    }
};

class Tester: public CodeTester{
    public:
    void testCode() override{
        cout << "tester testing code" << endl;
    }
};

class Manager : public TeamManager{
    public:
    void manageTeam() override{
        cout << "manager managing team" << endl;
    }
};
```
> Name interfaces after the role,starting with a capital.

> Does not LSP and ISP feel same?

| | **LSP (Liskov Substitution)** | **ISP (Interface Segregation)** |
| :--- | :--- | :--- |
| **Focus** | **Behavior** of the child class | **Size/Shape** of the interface |
| **Core Question** | *"If I swap the parent for this child, will the program's logic still behave correctly?"* | *"Is this interface forcing classes to implement methods they don't even need?"* |
| **Classic Symptom** | Unexpected side effects, broken math/invariants, or throwing errors in overridden methods | Giant interfaces where classes leave half the methods empty |
| **Mental Model** | **Don't lie** about what your methods do | **Don't bundle** unrelated methods into one contract |

> **Interview answer:** "ISP means a class shouldn't be forced to implement methods it doesn't need. If Employee has writeCode, testCode and manageTeam, a Tester has to fake two of them. I'd split it into CodeWriter, CodeTester and TeamManager."

## D - Dependency Inversion Principle(DIP)
High level module should not depend on low level module but rather both should depend on abstraction.

* *High-level module*: decides what should happen. It holds the business rules.
* *Low-level module*: knows how one step is actually done. It talks to things like databases, email, files or hardware.

Example:
```c++
class ReportService {
    MySQLDatabase db;
public:
    void generate() { db.fetchData(); }
};
```
The company moves to `MongoDB`, and you also want to test `generate()` without a real database. What gets in your way, and what would you change?  
- MongoDB has its own API, so with this design you'd have to edit `ReportService`
- Because `MySQLDatabase db` sits inside the class, you can't create a `ReportService` without it. To check one line of report text, you'd need a real database running.

`ReportService` needs only one thing: data. So make that the contract:  
```c++
class DataSource {
public:
    virtual string fetchData() = 0;
    virtual ~DataSource() = default;
};
```  
**Each database adjusts to the contract**   
```c++
class MySQLSource : public DataSource {
public:
    string fetchData() override { /* run a SQL SELECT */ return "mysql data"; }
};

class MongoSource : public DataSource {
public:
    string fetchData() override { /* call Mongo's find() */ return "mongo data"; }
};
```
**Pass it in from outside**  
```c++
class ReportService {
    DataSource& source;
public:
    ReportService(DataSource& s) : source(s) {}
    string generate() { return "Report: " + source.fetchData(); }
};
MongoSource mongo;
ReportService service(mongo);     // switched, and ReportService wasn't edited
```
**Testing is easy as well**  
```c++
class FakeSource : public DataSource {
public:
    string fetchData() override { return "test"; }
};

FakeSource fake;
ReportService service(fake);
assert(service.generate() == "Report: test");   // no database needed
```
![why inversion](assets/inversion.png)

> DIP vs. DI: DIP is the principle ("depend on an abstraction like DataSource, not MySQLSource"), while DI is the technique used to supply that dependency from outside (passing DataSource& into the constructor).   

> **Interview answer:** "DIP means high-level code shouldn't depend on low-level details; both should depend on an abstraction. If ReportService contains a MySQLDatabase, I can't switch databases or test it without editing it. I'd inject a DataSource interface, so MySQL, MongoDB or a fake can be passed in."


> DIP vs. DI: DIP is the principle ("depend on an abstraction like DataSource, not MySQLSource"), while DI is the technique used to supply that dependency from outside (passing DataSource& into the constructor).   

| | In one line | Your example |
|---|---|---|
| **S** | One reason to change | `Restaurant` |
| **O** | Add new types without editing | `Subscription` |
| **L** | A child can't ask for more or give less | `Bird` |
| **I** | Don't force functions a class can't use | `Developer`, `Tester` |
| **D** | Depend on a contract, not a detail | `ReportService` |