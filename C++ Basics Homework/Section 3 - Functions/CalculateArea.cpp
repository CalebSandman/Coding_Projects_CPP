#include <cstdio>
#include <iostream>

using namespace std;

double calculateArea(double length, double width);

int main()
{
double x, y;

    cout << "Enter length: ";
    cin >> x;
    cout << "Enter width: ";
    cin >> y;

    cout << "Area: " << calculateArea(x, y);

    return EXIT_SUCCESS;
}


double calculateArea(double length, double width)
{
    return length * width;
}