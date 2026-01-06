
//instanciation 
//The compiler generates the appropriate version of the function template based on the types of the arguments provided during the function call.
//For add(a, b), where both a and b are strings, the compiler generates a version of add that takes two string parameters.
//For add(5, 10.5), where 5 is an int and 10.5 is a double, the compiler generates a version of add that takes an int and a double as parameters.
#include <iostream>
#include <vector>
#include <list>
#include <cstring> //for strlen, strcpy, strcat
using namespace std;

template<typename T1, typename T2>
class Pair {
    private:
        T1 first;
        T2 second;
    public:
        Pair(T1 a, T2 b): first(a), second(b) {}

        void display(){
            cout << "First: " << first << ", Second: " << second << endl;
        }
};

struct Person {
    int age;
    string name;

    Person(int a, string n): age(a), name(n) {}

    friend ostream& operator << (ostream& os, const Person& obj){  //overloading << operator for Person
        os << "Person(Name: " << obj.name << ", Age: " << obj.age << ")";
        return os;
    }
};

template<class T1, class T2>
auto add(T1 a, T2 b){ //trailing return type no need to write -> decltype(a + b)
    return a + b;
}

template<typename T>
typename T::value_type sum(const T& container){
    typename T::value_type res = typename T::value_type{} ;  //intialize to default constructed value
    for (auto i : container){
        res += i;
    }
    return res;
}

// template specialization if we want to handle specific types differently
// we can also use function overloading instead of specialization
template<>
auto add<const char*, const char*>(const char* a, const char* b) { // return string handle the deletion of dynamic memory created
    int len1 = strlen(a);
    int len2 = strlen(b);
    char* result = new char[len1 + len2 + 1]; // dynamic memory allocation
    strcpy(result, a);
    strcat(result, b);
    return result;
}

int main(){
    string a = "Hello, ";
    string b = "World!";

    cout << add(a, b) << endl;
    // add("hello","world") will give error bcz they are const char*
    cout << add(5, 10.5) << endl;

    vector<int> v1 = {1, 2, 3};
    cout << sum(v1) << endl;

    list<double> l1 = {1.5, 2.5, 3.5};
    cout << sum(l1) << endl;

    Pair p1(10, 20.5);
    p1.display();

    Pair<string, string> p2("foo", "bar");
    p2.display();

    Pair<char, string> p3('A', a);
    p3.display();

    Person p4(20, "Rohit");
    Pair<int, Person> p5(1, p4);
    p5.display();

    cout << add("Hello, ", "Template!") << endl; //specialized version called

    return 0;
}