#include <bits/stdc++.h>
using namespace std;

class Car{
    public:
    string model;
    string brand;
    bool onEngine;
    virtual void start(){
        cout << "Starting " << model << "VROOM VROOM" << endl;
    }
    virtual void stop(){
        if(onEngine == false){
            cout << "Car is already stopped" << endl;
            return;
        }
        onEngine = false;
        cout << "Stopping " << model << endl; 
    }
    virtual ~Car() = default;
};
// car is of two types - manual and electric
class ManualCar : public Car{
    private:
        int gear;
    public:
        void changeGear(){
            if(!onEngine) cout << "car is not on!!" << endl;
            else{
                if(gear < 6) gear++;
                else cout << "Max gear already";
            }
        }
};
class ElectricCar : public Car{
    private:
        int batteryLevel;
    public:
        void chargeBattery(){
            cout << "Charging battery...." << endl;
        }
        int checkBatteryLevel(){
            return batteryLevel;
        }
};

int main(){
    
    return 0;
}