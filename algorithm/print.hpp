#pragma once

#include <iostream>
#include <list.hpp>

namespace example
{
    template <typename Range>
    void print(const Range& values)
    {
        for (const auto& v : values)
        {
            std::cout << v << ", ";
        }
        std::cout << std::endl;
    }
}

template <typename T>
std::ostream &operator<<(std::ostream &os, example::list<T> &list)
{
    for (auto i: list) 
    {
        os << i  << ", ";
    }
    std::cout << std::endl;
    return os;
}