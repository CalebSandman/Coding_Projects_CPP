#include <cstdio>
#include <iostream>

using namespace std;

void overloadFunct(int x);
void overloadFunct(int x, int y);

int main()
{
    overloadFunct(1, 1);

	return EXIT_SUCCESS;
}


void overloadFunct(int x)
{
	cout << "this is one version of a function " << x;
}

void overloadFunct(int x, int y)
{
	cout << "this is another function with the same name " << x << y;
}
