#include <cstdio>
#include <iostream>

using namespace std;

int main()
{
    //dynamic array
    int *arr = new int[5]{0, 1, 2, 3, 4};

    for(int i = 0; i < 5; i++)
        cout << arr[i] << endl;

    //delete array and set pointer to null
    delete[] arr;
    arr = nullptr;

    return EXIT_SUCCESS;
}