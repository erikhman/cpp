#pragma once
#include <boost/stl_interfaces/iterator_interface.hpp>
#include <boost/range/iterator_range.hpp>

#include <iostream>
#include <type_traits>
#include <list>
#include <vector>
#include <iterator>


template <typename Iterator, typename Fn>
struct transform_iterator:
    boost::stl_interfaces::iterator_interface<
        transform_iterator<Iterator, Fn>,
        typename std::iterator_traits<Iterator>::iterator_category,
        std::invoke_result_t<
            Fn,
            const typename std::iterator_traits<Iterator>::value_type &
        >
    >
{
    using base_type = boost::stl_interfaces::iterator_interface<
        transform_iterator<Iterator, Fn>,
        typename std::iterator_traits<Iterator>::iterator_category,
        std::invoke_result_t<
            Fn,
            const typename std::iterator_traits<Iterator>::value_type &
        >
    >;
    using base_type::operator ++;
    using base_type::operator --;
    using base_type::operator [];

    using difference_type = std::iterator_traits<Iterator>::difference_type;
    using retun_value = std::invoke_result_t<Fn, const typename std::iterator_traits<Iterator>::value_type &>;

    Iterator m_iterator;
    Fn m_fn;

    friend boost::stl_interfaces::access;

    transform_iterator (Iterator i, Fn f): m_iterator(i), m_fn(f)
    {
    }

    constexpr decltype(auto) operator * () const //auto return = m_fn(*m_iterator)
    {
        return m_fn(*m_iterator);
    }

    constexpr transform_iterator & operator ++ () noexcept

    {
        ++m_iterator;
        return *this;
    }

    constexpr transform_iterator & operator -- () noexcept
        requires (std::is_same_v<typename base_type::iterator_category, std::random_access_iterator_tag> or
        std::is_same_v<typename base_type::iterator_category, std::bidirectional_iterator_tag>)
    {
        --m_iterator;
        return *this;
    }

    constexpr bool operator == (const transform_iterator rhs) noexcept
        requires (std::is_same_v<typename base_type::iterator_category, std::random_access_iterator_tag> or
        std::is_same_v<typename base_type::iterator_category, std::forward_iterator_tag> or
        std::is_same_v<typename base_type::iterator_category, std::bidirectional_iterator_tag>)
    {
        return m_iterator == rhs.m_iterator;
    }

    constexpr transform_iterator & operator += (difference_type n)
        requires (std::is_same_v<typename base_type::iterator_category, std::random_access_iterator_tag>)
    {
    	m_iterator += n;
        return *this;
    }

    constexpr difference_type operator - (transform_iterator rhs) const
        requires (std::is_same_v<typename base_type::iterator_category, std::random_access_iterator_tag>)
    {
        return m_iterator - rhs.m_iterator;
    }


};

template <typename Fn>
struct transform_t 
{
    Fn f;
};

template <typename Fn>
transform_t<Fn> transform (Fn f)
{
    return transform_t<Fn>{f};
}

template <typename Iterator, typename Fn>
auto make_transform_iterator (Iterator i, Fn f)
{
    return transform_iterator<Iterator, Fn>(i,f);
}

template <typename Range, typename Fn>
decltype(auto) operator | (const Range & values, transform_t<Fn> t)
{
    auto first = make_transform_iterator(values.begin(), t.f);
    auto last = make_transform_iterator(values.end(), t.f);
    return boost::make_iterator_range(first, last);
}


