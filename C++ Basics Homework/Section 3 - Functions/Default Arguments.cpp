#include <cstdio>
#include <iostream>

using namespace std;

void defaultArg(int x = 0);

int main()
{
    defaultArg();

    return EXIT_SUCCESS;
}


void defaultArg(int x)
{
    if(x == 0)
        cout << "No argument was provided";
    else
        cout << "An argument was provided";
}