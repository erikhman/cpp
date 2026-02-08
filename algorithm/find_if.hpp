#pragma once

template <typename InputIterator, typename Fn>
InputIterator find_if (InputIterator first, InputIterator last, Fn f)
{
    while (first != last)
    {
        if (f(*first) == true)
        {
            return first;
        }
        else
        {
            ++first;
        }
        
    }
    return first;
}