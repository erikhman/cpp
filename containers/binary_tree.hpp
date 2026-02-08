#pragma once

#include <cstddef>
#include <iostream>
#include <utility>
#include <cmath>
#include <algorithm>
#include <functional>

namespace example
{

	template <typename Key, typename T, typename Compare = std::less<>>
	class binary_tree
	{
		private:
			struct node
			{
				T value;
				Key key;
				node * left;
				node * right;
				node * parent;
				int height; // Не с int не работает, так как у затычки высота - отрицательная

				Key f(T value)
				{
					return (value + 1);
				}

				node (const Key k, T num, int h)
				{
					value = num;
					key = k;
					left = nullptr;
					right = nullptr;
					parent = nullptr;
					height = h;
				}

				node(T num): node(num, f(num), 0)
				{

				}

				node(Key k, T num): node(k, num, 0)
				{

				}

				node(std::pair<const Key, T> pair): node(pair.first, pair.second, 0)
				{

				}

			};

			struct iterator_t
			{
				node * pointer;


				iterator_t(node* x)
				{
					pointer = x;
				}

				bool operator != (const iterator_t & other) const
				{
					return (pointer != other.pointer);
				}

				Key operator *() const
				{
					return (pointer->key);
				}

				void operator ++ ()
				{
					node * prev = pointer;

					if (pointer->right == nullptr) //Если правого сына нет, то единственный путь - наверх, там и находится следующий узел
					{
						pointer = pointer->parent;

						while (pointer->right == prev) //Подняться наверх нужно находясь слева от родительского узла
						{
							prev = pointer;
							pointer = pointer->parent;
						}

					}
					else // Иначе спускаемя в правое поддерево и берём там самое левое значение
					{
						pointer = pointer->right;

						if (pointer->left == nullptr)
						{

						}
						else
						{
							while (pointer->left != nullptr)
							{
								pointer = pointer->left;
							}
						}
					}
				}



				void operator -- () //Поменять возвр знач на iterator
				{
					node * prev = pointer;

					if (pointer->left == nullptr) //Если левого сына нет, то единственный путь - наверх, там и находится предыдущий узел
					{
						pointer = pointer->parent;

						while (pointer->left == prev)
						{
							prev = pointer;
							pointer = pointer->parent;
						}

					}
					else // Иначе спускаемя в правое поддерево и берём там самое левое значение
					{
						pointer = pointer->left;

						if (pointer->right == nullptr)
						{

						}
						else
						{
							while (pointer->right != nullptr)
							{
								pointer = pointer->right;
							}
						}
					} 
				}

			};



			node * m_root;

			node * m_head;

			node * m_tail;

			Compare m_compare;

			#ifdef __TEST__
			  public:
			  std::size_t right_rotate_counter = 0;
			  std::size_t left_rotate_counter = 0;
			  int tree_height = 0;
			#endif


		//---------------------------------------------------------
		public:

		using key_type = Key;
		using mapped_type = T;
		using key_compare = Compare;
		using value_type = std::pair<const Key, T>;
        using iterator = iterator_t;
        using const_iterator = const iterator_t;

		binary_tree ( const key_compare & comp = Compare{})
		{
			node * p = new node(mapped_type{}, key_type{}, -1);
			m_root = p;
			m_head = m_root;
			m_tail = m_root;
			m_compare = comp;


			node * e = new node{mapped_type{}, key_type{}, -1};
			(*m_root).right = e;
			e->parent = m_root;
		}

		binary_tree (const value_type val, const key_compare & comp = Compare{})
		{
			node * p = new node(val.first, val.second);
			m_root = p;
			m_head = m_root;
			m_tail = m_root;
			m_compare = comp;


			node * e = new node{mapped_type{}, val.second};
			(*m_root).right = e;
			e->parent = m_root;
		}

		// binary_tree (mapped_type value, const key_compare & comp = Compare{})
		// {
		// 	node * p = new node(value, key_type{});
		// 	m_root = p;
		// 	m_head = m_root;
		// 	m_tail = m_root;
		// 	m_compare = comp;

		// 	node * e = new node(mapped_type{}, 0); //затычка
		// 	(*m_root).right = e;
		// 	e->parent = m_root;			
		// }

		binary_tree(const std::initializer_list<value_type> & list, const key_compare & comp = Compare{})
		{
			auto i = list.begin();

			node * p = new node(*i);

			node * e = new node((*i).first, (*i).second, -1); //затычка

			m_compare = comp;

			e->parent = p;

			p->right = e;
			
			++i;

			m_root = p;

			m_head = p;

			m_tail = p;

			while (i != list.end())
			{
				insert(*i);
				++i;
			}			
		}

		template <typename Iterator>
		binary_tree(Iterator first, Iterator last, const key_compare & comp = Compare{})
		{
			node * p = new node(*first);

			node * e = new node((*first).first, (*first).second, -1); // затычка

			m_compare = comp;

			e->parent = p;

			p->right = e;			

			m_root = p;

			m_head = p;

			m_tail = p;

			++first;

			while (first != last)
			{
				insert(*first);


				++first;
			}
		}

		~binary_tree()
		{

			iterator t = begin();
			iterator prev = t;
			while (t != cend())
			{
				++t;
				delete prev.pointer;
				prev = t;
			}
			delete t.pointer;
		}

		void remove(key_type k)
		{
			remove(find(k));
		}

		void remove(iterator i)
		{
			if (i.pointer == nullptr)
			{

			}
			else
			{

				if (((i.pointer)->left == nullptr) && ((i.pointer)->right) == nullptr) 
				{

					iterator j = i;

					i.pointer = (i.pointer)->parent;

					if (m_head == j.pointer) 
					{
						m_head = i.pointer;
					}

					if (m_tail == j.pointer)
					{
						m_tail = i.pointer;
					}

					if ((i.pointer)->left == j.pointer)
					{
						delete j.pointer;
						(i.pointer)->left = nullptr;
						if ((i.pointer)->right == nullptr)
						{
							(i.pointer)->height -= 1;
						}					
					}
					else
					{
						delete (i.pointer)->right;
						(i.pointer)->right = nullptr;
						if ((i.pointer)->left == nullptr)
						{
							(i.pointer)->height -= 1;
						}
					}

					fix_height(i);

				}
				else
				{
					if (((i.pointer)->left != nullptr) && ((i.pointer)->right) != nullptr) 
					{
						iterator j((i.pointer)->left);

						j = find_max(j);

						std::swap((j.pointer)->key,(i.pointer)->key);
						std::swap((j.pointer)->value,(i.pointer)->value);

						remove(j);
					}
					else
					{
						
						iterator j = i;
						i.pointer = (i.pointer)->parent; 
						if ((j.pointer)->left == nullptr)
						{
							j.pointer = (j.pointer)->right;							
						}
						else
						{
							j.pointer = (j.pointer)->left;
						}

						if ((i.pointer)->right == (j.pointer)->parent)
						{
							delete (i.pointer)->right;
							(i.pointer)->right = j.pointer;							
						}
						else
						{
							delete (i.pointer)->left;
							(i.pointer)->left = j.pointer;
						}
						(j.pointer)->parent = i.pointer;

						fix_height(j);
					}
				}				
			}
		}

		iterator insert(const value_type val)
		{	

			if ((*m_root).height == -1)
			{
				(*m_root).key = val.first;
				(*m_root).value = val.second;
				(*m_root).height = 0;
				return iterator(m_root);
			}


			node * p = new node(val.first, val.second);
			
			iterator i(m_root);
			
			bool l = true;
			bool r = true;
			bool job = false;

			while (job == false)
			{
				if (m_compare(p->key, (i.pointer)->key)) 
				{
					r = false;					
					if ((i.pointer)->left != nullptr)
					{
						i.pointer = (i.pointer)->left;				
					}

					else
					{
						(i.pointer)->left = p;
						p->parent = i.pointer;
						job = true;
						if (l == true)
						{
							m_head = p;
						}
					}
				}
				else
				{	
					if (p->key == (i.pointer)->key)
					{
						std::swap(p->value, (i.pointer)->value);
					}
					else
					{
						l = false;
						if ((i.pointer)->right != nullptr)
						{
							(i.pointer) = (i.pointer)->right;

						}
						else
						{

							(i.pointer)->right = p;
							p->parent = (i.pointer);
							job = true;
							if (r == true) 
							{
								iterator tail(p);
								iterator prev(i);
								m_tail = prev.pointer;
								(prev.pointer)->key = p->key;
								std::swap((tail.pointer)->value, (prev.pointer)->value);
								std::swap((tail.pointer)->height, (prev.pointer)->height);
							}					
						}						
					}


				}
						
			}
			i.pointer = p;			
			fix_height(i);

			return i;

		}

		void fix_height(iterator i)
		{


			iterator first((i.pointer)->left);

			iterator second((i.pointer)->right);

			int h1 = 0;

			int h2 = 0;


			while (i.pointer != m_root)
			{
				i.pointer = (i.pointer)->parent;

				second.pointer = (i.pointer)->right;

				first.pointer = (i.pointer)->left;

				if (second.pointer != nullptr)
				{
					h2 = second.pointer->height;
				}
				else
				{
					h2 = -1;					
				}

				if (first.pointer != nullptr)
				{
					h1 = first.pointer->height;
				}
				else
				{
					h1 = -1;					
				}

				if (h1 - h2 == 2)
				{


					if (balance(first) != -1) 
					{
						if ((i.pointer)->height != 0)
						{
							(i.pointer)->height -= 1;
						}
						right_rotate(i);
						
						i.pointer = m_root;						
					}
					else
					{
						(first.pointer)->height -= 1;
						(i.pointer)->height -= 2; 
						double_right(i);
						i.pointer = m_root;
					}

				}
				else
				{
					if (h1 - h2 == -2)
					{		
					   	if (balance(second) != 1)
						{
							left_rotate(i);
							i.pointer = m_root;							
						}
						else
						{
							double_left(i);
							i.pointer = m_root;
						}

					}
					else
					{
						(i.pointer)->height = std::max(h1, h2) + 1;
					}
				}
			}


			#ifdef __TEST__
			  tree_height = (*m_root).height;
			#endif

		}


		iterator find(key_type k) const
		{
			iterator i(m_root);

			while (i.pointer != nullptr)
			{
				if (m_compare((i.pointer)->key, k))
				{
					i.pointer = (i.pointer)->right;
				} 
				else
				{
					if (k == (i.pointer)->key)
					{
						return i;
					}
					else
					{
						i.pointer = (i.pointer)->left;
					}
				}
			}
			return i; 
		}

		iterator find_max(iterator a) const
		{
			while ((a.pointer)->right != nullptr)
			{
				a.pointer = (a.pointer)->right;
			}
			if ((a.pointer)->height == -1)
			{
				(a.pointer) = (a.pointer)->parent;
			}
			return a;
		}

		iterator find_min (iterator a) const
		{
			while ((a.pointer)->left != nullptr)
			{
				a.pointer = (a.pointer)->left;
			}
			return a;			
		}


		void left_rotate(iterator a)
		{

			#ifdef __TEST__
			  ++left_rotate_counter;
			#endif

			iterator b((a.pointer)->right);
			auto tmp = (b.pointer)->left;
				

			(b.pointer)->left = a.pointer;
			(a.pointer)->right = tmp;
			if (tmp == nullptr)
			{

			}
			else
			{
				tmp->parent = a.pointer;				
			}


			iterator father((a.pointer)->parent);
			if (father.pointer == nullptr)
			{
				m_root = b.pointer;
				(b.pointer)->parent = nullptr;
			}
			else
			{
				(b.pointer)->parent = father.pointer;

				if ((father.pointer)->left == a.pointer)
				{
					(father.pointer)->left = b.pointer;
				}
				else
				{
					(father.pointer)->right = b.pointer;
				}

			}

			(a.pointer)->parent = b.pointer;				
		}
			
		

		void right_rotate(iterator a) 
		{
			#ifdef __TEST__
			  ++right_rotate_counter;
			#endif


			iterator b((a.pointer)->left);
			auto tmp = (b.pointer)->right; 
				

			(b.pointer)->right = a.pointer; 
			(a.pointer)->left = tmp;
			if (tmp == nullptr)
			{

			}
			else
			{
				tmp->parent = a.pointer;	
			}


			iterator father((a.pointer)->parent);
			if (father.pointer == nullptr)
			{
				m_root = b.pointer;
				(b.pointer)->parent = nullptr;
			}
			else
			{
				(b.pointer)->parent = father.pointer;

				if ((father.pointer)->right == a.pointer)
				{
					(father.pointer)->right = b.pointer;
				}
				else
				{
					(father.pointer)->left = b.pointer;
				}
	
			}

			(a.pointer)->parent = b.pointer;				
		}


		void double_left(iterator a)
		{
			iterator b((a.pointer)->right);
			right_rotate(b); 
			left_rotate(a);// <- Ошибка тут // Вроде как починил
		}

		void double_right(iterator a)
		{
			iterator b((a.pointer)->left);
			iterator c((b.pointer)->right);
			(c.pointer)->height += 1;
			left_rotate(b);
			right_rotate(a);
		}

		int balance(iterator a)
		{
			if (a.pointer != nullptr)
			{
				iterator first((a.pointer)->left);
				int h1;

				if (first.pointer == nullptr)
				{
					h1 = -1;
				}
				else
				{
					h1 = (first.pointer)->height;
				}

				iterator second((a.pointer)->right);

				int h2;

				if (second.pointer == nullptr)
				{
					h2 = -1;
				}

				else
				{
					h2 = (second.pointer)->height;
				}

				return (h1-h2);				
			}
			else
			{
				return 0;
			}

		}

		
		iterator begin()
		{
			iterator i(m_head);
			return i;
		}

		const iterator begin() const
		{
			iterator i(m_head);
			return i;
		}

		const iterator cbegin() const noexcept
		{
			iterator i(m_head);
			return i;
		}

		iterator end()
		{
			iterator i(m_tail);
			++i;
			return i;
		}

		const iterator end() const
		{
			iterator i(m_tail);
			++i;
			return i;
		}		

		const iterator cend() const noexcept
		{
			iterator i(m_tail);
			++i;
			return i;			
		}


		node * root() const 
		{
			return m_root;
		}

		bool empty() const
		{
			return ((*m_root).height == -1);
		}

		void in_order_traverse(const node * i) const 
		{
			if (i == nullptr)
			{

			}
			else
			{
				in_order_traverse(i->left);
				in_order_traverse(i->right);						
			}
		}




	};
};