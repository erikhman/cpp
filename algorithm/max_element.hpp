template <typename ForwardIter, typename Compare = std::greater<>>
ForwardIter max_element(ForwardIter first, ForwardIter last, Compare comp = Compare{})
{
	ForwardIter max = first;
	while (++first != last)
	{
		if (comp(*min, *first))
		{
			max = first;
		}
	}
	return max;
}