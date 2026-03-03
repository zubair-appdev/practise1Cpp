#include <iostream>
#include <cstring>
#include <memory>
#include <vector>

using namespace std;

void DoStuff(int **value)
{
    int *newValue = new int;
    *newValue = 20;
    *value = newValue;
}

class Buffer{
    char *data;
public:
    Buffer(const char *dataz)
    {
        cout<<"ctor called"<<endl;
        data = new char[strlen(dataz) + 1];
        strcpy(data,dataz);
    }

    Buffer(const Buffer &other)
    {
        cout<<"copy ctor called"<<endl;
        data = new char[strlen(other.data) + 1];
        strcpy(data,other.data);
    }

    Buffer& operator=(const Buffer &other)
    {
        cout<<"copy Assn called"<<endl;

        if(this != &other)
        {
        delete[] data;
        data = new char[strlen(other.data) + 1];
        strcpy(data,other.data);
        }

        return *this;
    }

    Buffer(Buffer &&other) noexcept
    {
        cout<<"move ctor called"<<endl;
        data = other.data;
        other.data = nullptr;
    }

    Buffer& operator=(Buffer &&other) noexcept
    {
        cout<<"move Assn called"<<endl;

        if(this != &other)
        {
            delete[] data;
            data = other.data;
            other.data = nullptr;
        }

        return *this;
    }

    void print()
    {
        cout<<data<<" "<<"data"<<endl;
    }

    ~Buffer()
    {
        cout<<"dtor called"<<endl;
        delete[] data;
    }
};

struct person
{
    int age;
    string name;

    bool operator>(const person& other) const
    {
        return age > other.age;
    }
};

class B;  // forward declaration

class A {
public:
    shared_ptr<B> ptrB;
    ~A() { cout << "A destroyed\n"; }
};

class B {
public:
    shared_ptr<A> ptrA;
    ~B() { cout << "B destroyed\n"; }
};

void DoWork(int x)
{
    cout<<"Do Work : "<<x<<endl;
}

void Task(void (*callback)(int), int x)
{
    cout<<"start task\n";
    cout<<"After sometime\n";

    callback(x);
}

//Inheritance Vs Composition Vs Aggregation

//Inheritance
class Animal
{
public:
    void eat(){cout<<"Animal eats\n";}
};

class Dog : public Animal
{

};

//Composition
class Engine
{
public:
    void start()
    {
        cout<<"Engine started\n";
    }
};

class Car
{
    Engine e1;

public:
    void startCar()
    {
        e1.start();
    }
};

//Aggregation

class food
{
public:
    food(string f) : foodItem(f)
    {
        cout<<foodItem<<" is created\n";
    }

    void addSpice()
    {
        cout<<"Spices are added for "<<foodItem<<endl;
    }

    ~food()
    {
        cout<<foodItem<<" is completed\n";
    }

private:
    string foodItem;
};

class Human
{
public:
    Human(string s,food* f1) : humanName(s), foodObj(f1)
    {
        cout<<"Human created "<<s<<endl;
        foodObj->addSpice();
    }

    ~Human()
    {
        cout<<"Human completed his work\n";
    }
private:
    string humanName;
    food *foodObj;
};


//Singleton class
class Singleton
{
public:
    static Singleton& getInstance()
    {
       static Singleton instance;
       return instance;
    }

    void show()
    {
        cout<<"Instance created\n";
    }
private:
    Singleton(){
        cout<<"Once created"<<endl;
    }; //private constructor to avoid object creation
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

//Dependency injection
class power
{
public:
    power(){
        cout<<"power constructor created"<<endl;
    }

    void show()
    {
        cout<<"acquired power function"<<endl;
    }

    ~power(){
        cout<<"power destructor created"<<endl;
    }
};

class Lion
{
public:
    Lion(const string& name) : lionName(name)
    {
        cout<<lionName<<" created ";
    }
    void acquirePower(power* m_p1)
    {
       p1 = m_p1;
       p1->show();
    }

private:
    power *p1; //If you use &p1 : then all referernces must be
    // initialized in constructor
    string lionName;
};


int main()
{
    cout << "Hello World!" << endl;

//    Buffer b1 = "zubair";

//    Buffer b2 = "junaid";

//    b2.print();

//    b2 = b1;

//    b2.print();

//    Buffer b3 = move(b2);
//    b3.print();

//    Buffer b4 = "rashid";

//    b4 = move(b3);
//    b4.print();

    //Packet parsing of 12 bytes

//    | Bytes | Field   | Size | Notes                  |
//    | ----- | ------- | ---- | ---------------------- |
//    | 0–1   | Header  | 2    | start marker           |
//    | 2–5   | Integer | 4    | little-endian          |
//    | 6–9   | Float   | 4    | IEEE 754 little-endian |
//    | 10–11 | Footer  | 2    | end marker             |

    vector<uint8_t> rawData = { 0xAA,0x55,
                                0x39,0x30,0x00,0x00,
                                0x9A,0x99,0x19,0x42,
                                0x55,0xAA};

    cout<<hex<<static_cast<int>(rawData[1])<<endl;

    uint32_t value;
    memcpy(&value,rawData.data()+2,4); //memcpy works for little endian only

    uint32_t bigEndValue = (rawData[2] << 24) |
                           (rawData[3] << 16) |
                           (rawData[4] << 8) | rawData[5];

    cout<<dec<<bigEndValue<<" :bigEndian"<<endl;

    uint32_t littleEndValue = (rawData[5] << 24) |
                           (rawData[4] << 16) |
                           (rawData[3] << 8) | rawData[2];

    cout<<dec<<littleEndValue<<" :littleEndian"<<endl;

    float decValue;
    memcpy(&decValue,rawData.data()+6,4);

    //30 39 00 00 are bytes - little endian
    cout<<dec<<value<<" "<<decValue<<endl;

    cout<<" ######################################## "<<endl;
    person p1;
    p1.age = 23;
    p1.name = "juanid";


    person p2;
    p2.age = 25;
    p2.name = "zubair";

    if(p1 > p1)
    {
        cout<<p1.name<<" is elder "<<endl;
    }
    else
    {
        cout<<p2.name<<" is elder "<<endl;
    }

    cout<<" ######################################## "<<endl;


    int *a = NULL;
    DoStuff(&a);
    cout << *a << endl;

    {
        shared_ptr<A> a = make_shared<A>();
        shared_ptr<B> b = make_shared<B>();

        a->ptrB = b;
        b->ptrA = a;
    }

    //Basic call back function implementation
    Task(DoWork,34);

    // Inheritance
    Dog d1;
    d1.eat();

    Car c1;
    c1.startCar();

    cout<<endl;


    //Calling Singleton instance
    //Without calling constructor things again we can use rem
    //functions  for s2 that is cool !!!
    Singleton &s1 = Singleton::getInstance();
    s1.show();

    Singleton &s2 = Singleton::getInstance();
    s2.show();

    cout<<&s1<<" "<<&s2<<endl; //see both objects pointing
    //same memory address


    //Dependency injection calling
    power junglePower;

    Lion l1("Simba");
    l1.acquirePower(&junglePower);

    Lion l2("Scar");
    l2.acquirePower(&junglePower);

    //Aggregate example
    food f1("Chapati");

    {
        Human male("zubair",&f1);
    }

    Human female("chasmi",&f1);


    return 0;
}
