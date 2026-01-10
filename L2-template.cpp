#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
using namespace std;

//template template parameter
// template<typename T, template<typename T1, typename T2> typename Container> //typename and class can be used interchangeably
template<typename T>
struct Comparator {
    bool operator()(const T& a, const T& b) const {
        return a < b;  // or your comparison logic
    }
};

template<typename T, typename Comp>
void sort(T begin, T end, Comp cmp){
    // Use the comparator's compare function
    std::sort(begin, end, [&cmp](const auto& a, const auto& b){
        return cmp.compare(a, b);
    }); 
}

template<typename T = int> //default type template parameter
class abc{
    T data;
    public:
        abc(T val): data(val){}

        void display(){
            cout << "Data: " << data << endl;
        }
};

// template specialization is done when we want to handle specific types differently
template<typename T>
class DynamicArray {
   vector<T> arr;
   public:
    void push(T val) {
        arr.push_back(val);
    }
    void print() {
        cout << "Dynamic Array : ";
        for (const auto& i : arr) {
            cout << i << " ";
        }
        cout << endl;
    }
    auto sum() {
        T res = T{};
        for (const auto& i : arr) {
            res += i;
        }
        return res;
    }
};

template<>
class DynamicArray<char> {
    string arr;
    public:
    void push(char ch){
        arr.push_back(ch);
    }
    void print() {
        cout << "Dynamic Array (char): " << arr << endl;
    }
};

template<int N> //non-type template parameter
class Square {
    public:
        static const int value = N * N;
};

//variadic templates
template<class T>
auto sum(T a) {
    return a;
}
template<class T, class... args>
auto sum(T a, args... rest){
    return a + sum(rest...);
}

int main(){

    abc<int> a1(12);
    a1.display();

    DynamicArray<int> arr;
    arr.push(10);
    arr.push(21);
    arr.push(45);
    arr.print();
    cout << "Sum: " << arr.sum() << endl;


    DynamicArray<string> arr2;
    arr2.push("Hello");
    arr2.push("I am Rohit");
    arr2.print();
    cout << "Sum: " << arr2.sum() << endl;


    DynamicArray<char> arr3;
    arr3.push('R');
    arr3.push('o');
    arr3.push('h');
    arr3.push('i');
    arr3.push('t');
    arr3.print();

    cout << "Square of 5: " << Square<5>::value << endl;

    vector<int> v = {5, 2, 8, 1};
    Comparator<int> comp;
    std::sort(v.begin(), v.end(), comp);
    cout << "Sorted vector: ";
    for (const auto& i : v) {
        cout << i << " ";
    }
    cout << endl;

    cout << sum(1, 2, 3, 4, 5) << endl;
    cout << sum(1.5, 2.5, 3.5) << endl;
    cout << sum(string("Hello, "), string("World!")) << endl;
    
    return 0;
}