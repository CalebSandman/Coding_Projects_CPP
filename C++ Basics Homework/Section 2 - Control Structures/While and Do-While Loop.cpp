#include <cstdlib>
#include <iostream>

using namespace std;

int main()
{
    int x = 0, y = 0;

    //x is not less than 0, will not loop and will print "0"
    while(x < 0)
    {
        x++;
    }
    cout << x << endl;

    //y will increment, y is not less than 0, will not loop and will print "1"
    do
    {
        y++;
    } 
    while(y < 0);
   cout << y;
}
