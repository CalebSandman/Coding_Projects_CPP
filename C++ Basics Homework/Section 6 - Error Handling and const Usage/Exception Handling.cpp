#include <cstdio>
#include <iostream>

using namespace std;

int main()
{
    int dividend, divisor;
    cout << "Enter dividend: ";
    cin >> dividend;
    cout << "Enter divisor: ";
    cin >> divisor;

    try
    {
        if(divisor != 0)
            cout << dividend / divisor;
        else
            throw divisor;
    }
    catch(int num)
    {
        cout << "Error. Divisor cannot be 0";
    }
    
    return EXIT_SUCCESS;
}