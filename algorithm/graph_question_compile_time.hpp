#include <array>
#include <tuple>
#include <string_view>
#include <algorithm>
#include <iostream>

template<unsigned int n>
struct summ 
{
    enum { value = n + summ<n-1>::value};
};

template<>
struct summ<0> 
{
    enum {value = 0};
};


constexpr std::size_t max_nodes = 7;

constexpr std::size_t max_ways = summ<max_nodes>::value - max_nodes; 

struct Edge 
{
    std::string_view from;
    std::string_view to;
};

// Граф в виде списка рёбер
constexpr std::array<Edge, max_ways> edges = 
{{
    {"a", "b"}, {"b", "c"}, {"c", "d"}, {"b", "f"}, {"b", "g"},
}};

constexpr std::array<std::string_view, max_nodes> nodes =
{{
    {"a"}, {"b"}, {"c"}, {"d"}, {"f"}, {"g"},
}};

constexpr auto find_neighbors(std::string_view node) 
{
    std::array<std::string_view, max_nodes> neighbors{};
    std::size_t count = 0;

    for (const auto& edge : edges) 
    {
        if (edge.from == node) 
        {
            neighbors[count++] = edge.to;
        } 
        else 
        {
            if (edge.to == node) 
            {
                neighbors[count++] = edge.from;
            }
        }
    }
    return neighbors;
}

template<class InputIt, class T = typename std::iterator_traits<InputIt>::value_type>
constexpr InputIt constexpr_find(InputIt first, InputIt last, const T& value)
{
    for (; first != last; ++first)
        if (*first == value)
            return first;
 
    return last;
}

constexpr bool find_path(std::string_view start, std::string_view end,
                         std::array<std::string_view, max_nodes>& path,
                         std::size_t depth = 0)
{
    if (start == end) 
    {
        path[depth] = start;
        return true;
    }

    path[depth] = start;
    std::array<std::string_view, max_nodes> neighbors = find_neighbors(start);

    for (std::size_t i = 0; i < max_nodes and !neighbors[i].empty(); ++i) 
    {
        if (constexpr_find(path.begin(), path.begin() + depth, neighbors[i]) == path.begin() + depth) 
        {
            if (find_path(neighbors[i], end, path, depth + 1)) 
            {
                return true;
            }
        }
    }
    path[depth] = "\0";
    return false;
}

template <std::size_t I = 0, std::size_t J = 1, std::size_t K = 0, typename Paths>
constexpr void compute_paths(Paths& paths) 
{
    if constexpr (I < max_nodes && !nodes[I].empty()) 
    {
        if constexpr (J < max_nodes && !nodes[J].empty()) 
        {
                std::array<std::string_view, max_nodes> path{};
                if (find_path(nodes[I], nodes[J], path)) 
                {
                    paths[K] = path;
                }
                compute_paths<I, J + 1, K + 1>(paths);
        } 
        else 
        {
            compute_paths<I + 1, I+2, K>(paths);
        }
    }
}



constexpr auto generate_all_paths() 
{
    std::array<std::array<std::string_view, max_nodes>,
               max_ways> paths{};

    compute_paths(paths);
    
    return paths;
}

constexpr auto all_paths = generate_all_paths();


// int main() 
// {
//     for (const auto& path : all_paths) 
//     {   
//         bool first = true;
//         auto step = path.begin();
//         while (step != path.end()) 
//         {
//             if (*step == "\0") 
//             {
//                 if (first == true)
//                 {
//                     break;
//                 }
//               std::cout << "]:"<< "("  << *path.begin() << ", " << *(--step)  << ")"; 
//               break;

//             }
//             if (!first)
//             {
//                std::cout << ", "; 
//             }
//             else
//             {
//                 std::cout << "[";
//             }
//             std::cout << "\"" << *step << "\"";
//             first = false;
//             ++step;
//         }
//         std::cout << "\n";
//     }
// }