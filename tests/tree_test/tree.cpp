#define __TEST__

#include <doctest/doctest.h>
#include <containers/binary_tree.hpp>
#include <initializer_list>
#include <cmath>

TEST_SUITE("tree_test")
{
	TEST_CASE("Дерево созданное из пустого множества - пустое")
	{
		example::binary_tree<int, int> t;
		CHECK(t.empty());		
	}
	TEST_CASE("При последовательном insert трёх элементов с возврастающими ключами, будет вызвано одно левое вращение")
	{
		example::binary_tree<int, int> t;
		t.insert({1, 1});
		t.insert({2, 2});
		t.insert({3, 3});


		CHECK(t.left_rotate_counter == 1);
	}

	TEST_CASE("При последовательном insert трёх элементов с убывающими ключами будет вызвано одно правое вращение")
	{
		example::binary_tree<int, int> t;
		t.insert({3, 3});
		t.insert({2, 2});
		t.insert({1, 1});

		CHECK(t.right_rotate_counter == 1);
	}

	TEST_CASE("Высота дерева всегда не превосходит 1.5*log(n+2)")
	{
		example::binary_tree <int, int> t;


		for (auto i = 1; i < 100; ++i)
		{
			t.insert({i,i});
		}

		CHECK(t.tree_height <  1.5 * std::log2(100 + 2));




	}

		

}