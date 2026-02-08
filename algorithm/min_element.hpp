template <typename ForwardIter, typename Compare = std::less<>>
ForwardIter min_element(ForwardIter first, ForwardIter last, Compare comp = Compare{})
{
	ForwardIter min = first;
	while (++first != last)
	{
		if (comp(*min, *first))
		{
			min = first;
		}
	}
	return min;
}