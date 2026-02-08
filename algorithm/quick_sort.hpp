template<typename BiderIter, typename Compare = std::less<>>
BiderIter split(BiderIter first, BiderIter last, const typename BiderIter::value_type& pivot, Compare comp = Compare{})
{
    BiderIter head = first;
    BiderIter tail = std::prev(last);
    while (head != tail) 
    {
        while (comp(*head, pivot)) 
        {
            if (++head == tail) 
            {
                return head;
            }
        }
        while (comp(pivot, *tail)) 
        {
            if (--tail == head) 
            {
                return head;
            }
        }
        std::iter_swap(head, tail);
        if (++head == tail--) 
        {
            return head;
        }
    }
    return head;
}



template <typename BiderIter, typename Compare = std::less<>>
void quick_sort(BiderIter first, BiderIter last, Compare comp = Compare{})
{
	if (first == last)
	{

	}
	else
	{
		auto pivor = *first;
		BiderIter key_iter = split(first, last, pivor, comp);

		quick_sort(first, key_iter, comp);

		quick_sort(++first, last, comp);
	}
}