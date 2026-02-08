#include <iterator>


template <typename RandomIter, typename Compare = std::less<>>
void sift_down(RandomIter root, RandomIter last, Compare comp = Compare{})
{
	long int root_index = 0;

	long int size = std::distance(root, last);

	auto start = root;

	RandomIter left_subheap = root;

	RandomIter right_subheap = root;

	left_subheap = std::next(root, 2*root_index + 1);

	if (2*root_index + 2 >= size)
	{
		right_subheap = left_subheap;
	}
	else
	{
		right_subheap = std::next(start, 2*root_index + 2);			
	}

	while((comp(*root, *left_subheap) or comp(*root, *right_subheap)) and std::distance(start, root) < size/2)
	{

		if (comp(*right_subheap, *left_subheap))
		{
			std::swap(*left_subheap, *root);
			root = left_subheap;			
			root_index = std::distance(start, root);

		}	
		else
		{
			std::swap(*right_subheap, *root);
			root = right_subheap;			
			root_index = std::distance(start, root);
		}


		left_subheap = std::next(start, 2*root_index + 1);

		if (2*root_index + 2 >= size)
		{
			right_subheap = left_subheap;
		}
		else
		{
			right_subheap = std::next(start, 2*root_index + 2);			
		}



	}
}

template <typename RandomIter, typename Compare = std::less<>>
void real_max_heap(RandomIter first, RandomIter last, Compare comp = Compare{})
{
	auto size = std::distance(first, last);

	auto start = first;

	auto index = 0;

	auto left_subheap = first;

	auto right_subheap = first;

	while (index < size/2)
	{
		right_subheap = std::next(start, 2*index + 2);
		left_subheap = std::next(start, 2*index + 1);
		++index;
		if (comp(*first, *right_subheap) )
		{
			std::swap(*right_subheap, *first);
		}
		if (comp(*first, *left_subheap))
		{
			std::swap(*left_subheap, *first);
		}
		++first;
	}
}

template <typename RandomIter, typename Compare = std::less<>>
void max_heap(RandomIter first, RandomIter last, Compare comp = Compare{})
{
	--last;
	auto size = std::distance(first,last);
	auto index = size;

	auto parent_iterator = first;

	auto index_iterator = last;

	auto neightbor_iterator = last;

	while (index_iterator != first)
	{
		parent_iterator = std::next(first, (index - 1)/2 );

		if (2 * (std::distance(first, parent_iterator)) + 2 == index)
		{
			neightbor_iterator = std::next(index_iterator, -1);			
			index -= 2;
		}
		else
		{
			if (2*std::distance(first, parent_iterator) + 2 > index)
			{
				neightbor_iterator = index_iterator;
				index -= 1;
			}
			else
			{

			}
		}

		if (comp(*neightbor_iterator, *index_iterator))
		{
			if(comp(*index_iterator, *parent_iterator))
			{

			}
			else
			{
				std::swap(*index_iterator, *parent_iterator);
			}
		}
		else
		{
			if(comp(*neightbor_iterator, *parent_iterator))
			{

			}
			else
			{
				std::swap(*neightbor_iterator, *parent_iterator);
			}
		}

		index_iterator = --neightbor_iterator;
	}
	real_max_heap(first, last, comp);

}





template <typename RandomIter, typename Compare = std::less<>>
void heap_sort(RandomIter first, RandomIter last, Compare comp = Compare{})
{
	long int count = std::distance(first, last) - 1;
	max_heap(first, last, comp);

	while (count != 0)
	{
		--last;
		std::swap(*first, *last);
		--count;
		sift_down(first, last, comp);
	}


}