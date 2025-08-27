#include <iostream>

using namespace std;

long long int Find_Nearest_OnesNum(long long int target, long long int OnesNum = 1)
{

    if (OnesNum > target)
    {
        long long int prev_OnesNum = OnesNum / 10;
        if (abs(target - OnesNum) < abs(target - prev_OnesNum))
            return OnesNum;
        else
            return prev_OnesNum;
    }
    OnesNum = OnesNum * 10 + 1;
    return Find_Nearest_OnesNum(target, OnesNum);
}

int count_number_digits(long long int number)
{

    if (number / 10 == 0)
        return 1;

    return 1 + count_number_digits(number / 10);
}

int Count_One_Digits(long long int number)
{

    if (number == 0)
        return 0;

    long long int nearest_onesNum;

    nearest_onesNum = Find_Nearest_OnesNum(number);
    return count_number_digits(nearest_onesNum) + Count_One_Digits(abs(number - nearest_onesNum));
}

int main()
{

    long long int number;

    cin >> number;
    cout << Count_One_Digits(number) << endl;
    return 0;
}