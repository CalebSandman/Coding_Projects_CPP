#include <cstdio>
#include <iostream>

using namespace std;

void funct(const int &n)
{
    cout << "This function cannot change this value: " << n << endl;
}

int main()
{
    const int x = 10;
    cout << "This value cannot be changed: " << x << endl << endl;

    int y = 20;
    funct(y);
    cout << "But now that I'm out of the function I can. Look... " << ++y;

    return EXIT_SUCCESS;
}