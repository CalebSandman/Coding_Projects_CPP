#include <cstdio>
#include <iostream>

using namespace std;

int main()
{
    int x = 3;
    int *ptr = &x;

    cout << "number printed from pointer: " << *ptr;

    return EXIT_SUCCESS;
}