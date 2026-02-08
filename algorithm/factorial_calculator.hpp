#include <iostream>
#include <vector>
#include <algorithm>


//Подсчитать факториал 2000


bool is_not_zero(int val)
{
	return val != 0;
}

class big_factorial_calculator
{
	std::vector<short> m_base;

public:
	big_factorial_calculator() : m_base(2)
	{
		m_base[0] = 1;
		m_base[1] = -1;
	}

	big_factorial_calculator(int size) : m_base(size)
	{
		m_base[0] = 1;
		m_base[1] = -1;
	}

	auto operator * (int value) 
	{
		// std::cout << "Calling * operator with argument = " << value << ", vector size = " << m_base.size();

		std::vector<short> new_base(m_base.size());
		
		auto power = std::prev(std::find(m_base.begin(), m_base.end(), -1));

		int new_start{0};

		int result{0};

		int number{0};

		int new_power{0};



		while (power >= m_base.begin())
		{
			result = *power * value;

			new_power = new_start; 

			while (result >= 10)
			{
				number = result % 10;
				new_base[new_power] += number;

				fix_number(new_base, new_power);

				result = result / 10;

				++new_power;
			}

			new_base[new_power] += result;
			fix_number(new_base, new_power);
			--power;
			++new_start;		
		}

		std::reverse(new_base.begin(), new_base.end());

		new_base.push_back(-1);

		m_base = new_base;

	}

	void fix_number(std::vector<short> & values, int index)
	{	
		if (values[index] >= 10)
		{
			values[index] -= 10;
			values[index + 1] += 1;
			fix_number(values, index);
		}
	}



	void print()
	{
		auto i = std::find_if(m_base.begin(), m_base.end(), is_not_zero);
		while (*i != -1)
		{
			std::cout << *i;
			++i;
		}
		std::cout << std::endl;
	}


// int main()
// {
//     big_factorial_calculator calc(50000);
//     for(auto i = 1; i <= 2000; ++i)
//     {
//         calc * i;
//     }
//     calc.print();

// }



};