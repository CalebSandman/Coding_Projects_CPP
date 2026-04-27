#include <cstdlib>
#include <iostream>

using namespace std;

int main()
{
    int i;

    cout << "Enter an integer: ";
    cin >> i;

    if(i > 0)
        cout << "Positive";
    else if(i < 0)
        cout << "Negative";
    else
        cout << "Zero";

    return EXIT_SUCCESS;
}