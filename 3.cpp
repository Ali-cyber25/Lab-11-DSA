#include <iostream>
using namespace std;

int findMax(int arr[],int size)
{
	if (size == 1)
	{
		return arr[0];
	}

	int max = findMax(arr, size - 1);

	if (arr[size -1] > max)
	{
		return arr[size - 1];
	}
	else
	{
		return max;
	}
}

int main()
{
	int arr[] = { 2,3,1,7.4 };
	int size = 5;

	int maximun = findMax(arr, size);

	cout << "Maximun Value in array is: " << maximun << endl;
	return 0;
}