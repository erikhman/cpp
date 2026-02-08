#include <doctest/doctest.h>
#include <containers/vector.hpp>


TEST_SUITE("vector_test")
{
	TEST_CASE("Вектор, созданный из пустого множества элементов, пуст")
	{
		const auto t = example::vector<int> {};
		CHECK(t.empty());		
	}

	TEST_CASE("Размер вектора, созданного из пустого множества элементов, равен нулю")
    {
        const auto t = example::vector<int> {};
        CHECK(t.size() == 0);
    }

    //     CHECK(sum_calls == 1);
    // }
}