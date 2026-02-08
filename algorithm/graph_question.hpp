#include <vector>
#include <unordered_map>
#include <map>
#include <algorithm>
#include <queue>
#include <unordered_set>
#include <iostream>
#include <list>


class Graph
{
	std::unordered_map<char, std::vector<char>> m_data;


	bool is_cyclic_until(char start, std::unordered_map<char, bool>& visited, char parent)
	{
		visited[start] = true;
		for (char adjacent: m_data[start])
		{
			if (!visited[adjacent])
			{
				if (is_cyclic_until(adjacent, visited, start))
				{
					return true;
				}

			}
			else
			{
				if (parent != adjacent)
				{
					return true;
				}
			}
		}
		return false;
	}


	void find_way(char start, char finish, std::vector<char>& way)
	{
		std::queue<char> q;
		q.push(start);

		std::unordered_set<char> visited;
		visited.insert(start);

		std::unordered_map<char, char> parent;

		while (!q.empty()) 
		{
		    char current = q.front();
		    q.pop();

		    if (current == finish) 
		    {
		        while (current != start) 
		        {
		            way.push_back(current);
		            current = parent[current];
		        }

		        way.push_back(start);
		        std::reverse(way.begin(), way.end());
		    }

		    for (char adjacent : m_data[current]) 
		    {
		        if (visited.find(adjacent) == visited.end()) 
		        {
		            visited.insert(adjacent);
		            parent[adjacent] = current; 
		            q.push(adjacent);
		        }
		    }
		}
	}

	bool is_cyclic()
	{
		std::unordered_map<char, bool> visited;

		for (auto & node: m_data)
		{
			visited[node.first] = false;
		}

		for (auto & node : m_data)
		{
			if (!visited[node.first])
			{
				if (is_cyclic_until(node.first, visited, '\0'))
				{
					return true;
				}
			}
		}
		return false;
	}

public:

	std::list<std::vector<char>> get_all_paths()
	{
		std::list<std::vector<char>> res{};

		std::vector<char> nodes;

		if (is_cyclic())
		{
			std::cout << "graph contains a cycle" << std::endl;
		}

		for (auto & node: m_data)
		{
			nodes.push_back(node.first);
		}

		std::vector<char> way;

		for (auto i = nodes.begin(); i != nodes.end(); ++i)
		{
			for (auto j = std::next(i); j != nodes.end(); ++j)
			{
				char start = *i;
				char finish = *j;

				find_way(start, finish, way);
				{
					res.push_back(way);

					way.clear();

				}

			}
		}
		return res;
	}



	void add_edge(char first, char second)
	{

		m_data[first].push_back(second);
		m_data[second].push_back(first);

	}	

};





// int main()
// {
// 	Graph g;

//     g.add_edge('b', 'c');
//     g.add_edge('a', 'b');
//     g.add_edge('c', 'd');
//     g.add_edge('h', 'x');
//     g.add_edge('b', 'g');
//     g.add_edge('b', 'h');
//     g.add_edge('a', 'y');
//     g.add_edge('c', 'f');

// 	std::list<std::vector<char>> ways = std::move(g.get_all_paths());

// 	for (auto x: ways)
// 	{
// 		std::cout << '(' << x.front() << ',' << x.back() << "):[";
// 		auto y = x.begin();
// 		while (y != --x.end())
// 		{
// 			std::cout << '(' << *y << ',' << *(++y) << "),";
// 		}
// 		std::cout << "]" << std::endl;
// 	}
// }