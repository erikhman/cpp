#include <boost/stl_interfaces/iterator_interface.hpp>
//Проверка того что виден буст


#include <iostream>
#include <vector>
#include <typeinfo>
#include <any>



int main ()
{
    example::any_t a{2};
    std::cout << "inside of any : " << a.type().name() << std::endl;
    a = std::vector<int>{1,2,3};
    std::cout << "inside of any " << a.type().name() << std::endl;
    a = 'c';
    std::cout << "inside of any " << a.type().name() << std::endl;
}
