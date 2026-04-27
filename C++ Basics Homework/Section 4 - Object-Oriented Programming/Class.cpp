#include <cstdio>
#include <iostream>

using namespace std;

class Rectangle
{
    int length, width;

    public:
        void setValues(int area, int perimiter);
        int getArea();
        int getPerimiter();
    
};

//class, Rectangle, function definitions
void Rectangle::setValues(int l, int w)
{
    length = l;
    width = w;
}
int Rectangle::getArea()
{
    return length * width;
}
int Rectangle::getPerimiter()
{
    return length * 2 + width * 2;
}

//main
int main()
{
    Rectangle rct;
    rct.setValues(5, 6);
    cout << "Area: " << rct.getArea() << endl;
    cout << "Perimiter: " << rct.getPerimiter();

    return EXIT_SUCCESS;
}