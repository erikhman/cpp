#include <iostream>
#include <string>
#include <unordered_map>

struct calculation_base
{
	std::string m_string;

	calculation_base()
	{
		m_string = "000000";
	}

	void increment(auto position)
	{
		switch(*position)
		{
		case '0':
			*position = '1';
			break;
		case '1':
			*position = '2';
			break;
		case '2':
			*position = '3';
			break;
		case '3':
			*position = '4';
			break;
		case '4':
			*position = '5';
			break;
		case '5':
			*position = '6';
			break;
		case '6':
			*position = '7';
			break;
		case '7':
			*position = '8';
			break;
		case '8':
			*position = '9';
			break;
		case '9':
			*position = 'A';
			break;
		case 'A':
			*position = 'B';
			break;
		case 'B':
			*position = 'C';
			break;
		case 'C':
			while(*position == 'C' and position != m_string.begin())
			{
				*position = '0';
				--position;
			}
			if (position == m_string.begin() and *position == 'C')
			{
				*position = '0';
			}
			else
			{
				increment(position);
			}
			break;																		
		}
	}

	int calculate_sum() const
	{
		int s{0};

		for (auto x: m_string)
		{
			switch(x)
			{
			case('A'):
				s += 10;
				break;
			case('B'):
				s += 11;
				break;
			case('C'):
				s += 12;
				break;
			default:
				s += x - '0';
				break;
			}

		}
		return s;
	}

	bool empty() const
	{
		return m_string == "000000";
	}

};

std::unordered_map<int, unsigned long long> sum_numbers{};

void full_table()
{
	calculation_base base{};

	sum_numbers[base.calculate_sum()] += 1;

	base.increment(std::prev(base.m_string.end(), 1));

	while (!base.empty())
	{

		std::cout << base.m_string << ", summ of numbers = " << base.calculate_sum() <<std::endl;

		sum_numbers[base.calculate_sum()] += 1;

		base.increment(std::prev(base.m_string.end(), 1));
	}

	unsigned long long s{0};

	for (auto x: sum_numbers)
	{
		std::cout << "sum equals - " << x.first << ", number of 6 digit numbers - " << x.second << ", number of pairs - " << x.second*x.second *13 << std::endl;
		s += (x.second * x.second * 13);
	}

	std::cout << "Total number of possible numbers - " <<s;
}

// int main ()
// {

//     full_table();

//     return 0;
// }