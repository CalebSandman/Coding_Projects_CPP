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

class Square : public Rectangle
{
    //you only said the class needs to inherit Rectangle, not that the Square class needed to have any meaning
};

//main
int main()
{
    Rectangle rct;
    rct.setValues(5, 6);
    cout << "Rectangle (5, 6)" << endl;
    cout << "Area: " << rct.getArea() << endl;
    cout << "Perimiter: " << rct.getPerimiter() << endl << endl;

    Square sqr;
    sqr.setValues(5,5);
    cout << "Square (5, 5)" << endl;
    cout << "Area: " << sqr.getArea() << endl;
    cout << "Perimiter: " << sqr.getPerimiter() << endl;

    return EXIT_SUCCESS;
}