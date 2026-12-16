#include <iostream>
using namespace std;

int findLargest(int arr[], int n)
{
    if (n == 1)
        return arr[0];

    int largest = findLargest(arr, n - 1);

    if (arr[n - 1] > largest)
        return arr[n - 1];

    return largest;
}

bool subsetSum(int arr[], int n, int target)
{
    if (target == 0)
        return true;

    if (n == 0)
        return false;

    if (arr[n - 1] <= target)
    {
        return subsetSum(arr, n - 1, target - arr[n - 1])
            || subsetSum(arr, n - 1, target);
    }

    return subsetSum(arr, n - 1, target);
}

int magicNumber(int arr[], int n)
{
    if (n < 2)
        return -1;

    int largest = findLargest(arr, n);

    int temp[100];
    int j = 0;
    bool removed = false;


    for (int i = 0; i < n; i++)
    {
        if (arr[i] == largest && !removed)
        {
            removed = true;
        }
        else
        {
            temp[j++] = arr[i];
        }
    }

    if (subsetSum(temp, j, largest))
        return largest;

    return magicNumber(temp, j);
}

int main()
{
    int arr[] = { 2, 3, 5, 8, 13 };
    int n = 5;

    cout << "Magic Number: "
        << magicNumber(arr, n);

    return 0;
}
