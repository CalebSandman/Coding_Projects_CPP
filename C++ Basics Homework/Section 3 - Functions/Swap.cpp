#include <cstdio>
#include <iostream>

using namespace std;

void swapInts(int& x, int& y);

int main()
{
    int x = 10, y = 20;
    cout << "x: " << x << endl << "y: " << y << endl << endl;

    swapInts(x, y);
    cout << "x: " << x << endl << "y: " << y;

	return EXIT_SUCCESS;
}


void swapInts(int& x, int& y)
{
	int temp = x;
    x = y;
    y = temp;
}
