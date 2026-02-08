#include <algorithm>
#include <cassert>

template <typename InputIterator1, typename InputIterator2, typename OutputIteraotr>

void set_intersect(InputIterator1 first1, InputIterator1 last1,
					InputIterator2 first2, InputIterator2 last2,
					OutputIteraotr out)
{
	assert(std::is_sorted(first1, last1));
	assert(std::is_sorted(first2, last2));

	while (first1 != last1)
	{
		while (*first1 > *first2)
		{
			if (*first1 == *first2)
			{
				*out = *first1;
				++out;
			}
			if (first2 == last2)
			{
				break;
			}
			else
			{
				++first2;				
			}

		}
		++first1;
	}
}

template <typename InputIterator1, typename InputIterator2, typename OutputIteraotr, typename Compare>

void set_intersect(InputIterator1 first1, InputIterator1 last1,
					InputIterator2 first2, InputIterator2 last2,
					OutputIteraotr out, Compare compare)
{
	assert(std::is_sorted(first1, last1));
	assert(std::is_sorted(first2, last2));

	while (first1 != last1)
	{
		while (comp(*first2, *first1))
		{
			if (!comp(*first1, *first2))
			{
				*out = *first1;
				++out;
			}
			if (first2 == last2)
			{
				break;
			}
			else
			{
				++first2;				
			}

		}
		++first1;
	}
}