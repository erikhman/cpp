template <typename ForwardIter, typename UnarPred>
ForwardIter partition(ForwardIter first, ForwardIter last, UnarPred p)
{
	auto head = first;
	while (head != last)
	{
		if (p(*head))
		{
			std::swap(*head, *first);
			++first;
		}
		++head;
	}
	return first;
}