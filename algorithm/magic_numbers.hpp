#include<iostream>
#include<vector>

int calculate_magic_number(std::vector<long int>& numbers, long int x)
{
	if (x < 0)
	{
		return 0;
	}
	if (numbers[x] == 0)
	{
		numbers[x] = calculate_magic_number(numbers, x - 1) + 
					 calculate_magic_number(numbers, x - 3) +
					 calculate_magic_number(numbers, x - 5) +
					 calculate_magic_number(numbers, x - 7) +
					 calculate_magic_number(numbers, x - 9) +
					 calculate_magic_number(numbers, x - 11) +
					 calculate_magic_number(numbers, x - 13) +
					 calculate_magic_number(numbers, x - 15) +
					 calculate_magic_number(numbers, x - 17) +
					 calculate_magic_number(numbers, x - 19) +
					 calculate_magic_number(numbers, x - 21) +
					 calculate_magic_number(numbers, x - 23) +
					 calculate_magic_number(numbers, x - 25);

		if (numbers[x] >= 100000)
		{
			numbers[x] = numbers[x] % 100000;
		}

	}
	return numbers[x];
}


// int main()
// {
// 	std::vector<int> numbers(100000);
// 	numbers[0] = 0;
// 	numbers[1] = 1;

// 	int value = 0;

// 	for(auto i = 0; i <= 99999; ++i)
// 	{
// 		value = calculate_magic_number[i];
// 		std::cout << "value number " << i << " equals - " << "value";
// 	}
// }