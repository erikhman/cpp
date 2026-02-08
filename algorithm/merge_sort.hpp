#include <iostream>
#include <iterator>
#include <vector>


template <typename RandomIter, typename Compare = std::less<>>
void merge(RandomIter first, RandomIter middle, RandomIter last, Compare comp = Compare{})
{
	std::vector <typename RandomIter::value_type> new_vector;
	new_vector.reserve(std::distance(first, last));
	RandomIter left = first;
	RandomIter right = middle;
	while (left != middle and right != last)
	{
		if (comp(*right, *left))
		{
			new_vector.push_back(*right);
			++right;
		}
		else
		{
			new_vector.push_back(*left);
			++left;
		}
	}
	new_vector.insert(new_vector.end(), left, middle);
	new_vector.insert(new_vector.end(), right, last);
	std::move(new_vector.begin(), new_vector.end(), first);
}

template <typename RandomIter, typename Compare = std::less<>>
void merge_sort(RandomIter first, RandomIter last, Compare comp = Compare{})
{	
	long int distance = std::distance(first, last);

	if (distance > 1)
	{
		auto middle = std::next(first, distance/2);

		merge_sort(first, middle, comp);

		merge_sort(middle, last, comp);

		merge(first, middle, last, comp);
	}
	else
	{

	}
}

