#include <iostream>
#include <cstdlib>
#include <typeinfo>

using namespace std;

template<typename T1, typename T2> class Pair
{
    T1 first;
    T2 second;

    public:
        Pair(T1 x, T2 y) : first(x), second(y)
        {
            
        }

        void printPair()
        {
            cout << first << ", " << second << '\n' << endl;
        }
};

int main()
{
    Pair<int, string> p1(25, "Hello");
    Pair<char, double> p2('S', 36.22);
    Pair<float, double> p3(12.5555, 12.5555);
    Pair<string, char> p4("Worl", 'd');
    Pair<int, char> p5(1, '1');

    cout << "int, string" << endl;
    p1.printPair();

    cout << "char, double" << endl;
    p2.printPair();

    cout << "float, double" << endl;
    p3.printPair();

    cout << "string, char" << endl;
    p4.printPair();

    cout << "int, char" << endl;
    p5.printPair();

    return EXIT_SUCCESS;
}