#pragma once

#include <type_traits>

namespace example
{
	template <typename... Types>
	class tuple;

	template<>
	class tuple<>
	{
	public:
		tuple() = default;
	};

	template<typename Head, typename... Tail>
	class tuple<Head, Tail...> : private tuple<Tail...>
	{
	private: 
		Head head;

	public:
		tuple() : tuple<Tail...>(), head()
		{

		}

		tuple(const Head& head, const Tail&... tail): 	
			tuple<Tail...>(tail...), head(head)
		{

		}
		tuple (Head && head, Tail&&... tail):
			tuple<Tail...>(std::forward<Tail>(tail)...), head(std::forward<Head>(head))
		{

		}

		tuple (const tuple& other) = default;

		tuple (tuple&& other) = default;

		tuple & operator = (const tuple & other) = default;

		tuple & operator = (tuple && other) = default;


		template <std::size_t I>
		auto& get()
		{
			if constexpr (I == 0)
			{
				return head;
			}
			else
			{
				return tuple<Tail...>::template get<I-1>();
			}
		}

		template <std::size_t I>
		const auto& get() const
		{
			if constexpr (I == 0)
			{
				return head;
			}
			else
			{
				return tuple<Tail...>::template get<I-1>();
			}
		}

		template<typename T>
		T &get()
		{
			if constexpr(std::is_same<T, Head>::value)
			{
				return head;
			}
			else
			{
				return tuple<Tail...>::template get<T>();
			}
		}

	};
}

	template<typename... Types>
	auto make_tuple(Types&&... args)
	{
		return example::tuple<std::decay_t<Types>...>(std::forward<Types>(args)...);
	}

	template<std::size_t I, typename Tuple>
	struct tuple_element;

	template<std::size_t I, typename Head, typename... Tail>
	struct tuple_element<I, example::tuple<Head, Tail...>>: tuple_element<I - 1, example::tuple<Tail...>>
	{

	};
	template <typename Head, typename... Tail>
	struct tuple_element<0, example::tuple<Head, Tail...>>
	{
		using type = Head;
	};


	template<std::size_t I, typename Tuple>
	using tuple_element_t = typename tuple_element<I, Tuple>::type;

	template<typename Tuple>
	struct tuple_size;

	template< typename... Types >
	struct tuple_size< example::tuple<Types...> >
    	: std::integral_constant<std::size_t, sizeof...(Types)> { };

	template <typename Tuple>
	constexpr std::size_t tuple_size_v = tuple_size<Tuple>::value;

