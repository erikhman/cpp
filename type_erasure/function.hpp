#include <memory>

template <typename T>
class function;

template <typename R, typename... Args>
class function<R(Args...)>
{
    using invoke_fn_t = R (*) (char *, Args &&...);
    using construct_fn_t = void (*) (char*, char*);
    using destroy_fn_t = void (*) (char*);
    
    template <typename Functor>
    static R invoke_fn(Functor* fn, Args&&... args)
    {
        return (*fn)(std::forward<Args>(args)...);
    }

    template <typename Functor>
    static void construct_fn(Functor* construct_dst, Functor* construct_src)
    {
        new (construct_dst) Functor(*construct_src);
    }

    template <typename Functor>
    static void destroy_fn(Functor* f)
    {
        f->~Functor();
    }

    invoke_fn_t invoke_f;
    construct_fn_t construct_f;
    destroy_fn_t destroy_f;
    std::unique_ptr<char[]> data_ptr;
    size_t data_size;
public:
    function()
    {
        invoke_f = nullptr;
        construct_f = nullptr;
        destroy_f = nullptr;
        data_ptr = nullptr;
        data_size = 0;
    }

    template <typename Functor>
    function(Functor f)
        : invoke_f(reinterpret_cast<invoke_fn_t>(invoke_fn<Functor>))
        , construct_f(reinterpret_cast<construct_fn_t>(construct_fn<Functor>))
        , destroy_f(reinterpret_cast<destroy_fn_t>(destroy_fn<Functor>))
        , data_ptr(new char[sizeof(Functor)])
        , data_size(sizeof(Functor))
    {
        this->construct_f(this->data_ptr.get(), reinterpret_cast<char*>(&f));
    }

    function(function const& other)
    {
        invoke_f = other.invoke_f;
        construct_f = other.construct_f;
        destroy_f = other.destroy_f;
        data_size = other.data_size;

        if (this->invoke_f) 
        {
            this->data_ptr.reset(new char[this->data_size]);
            this->construct_f(this->data_ptr.get(), other.data_ptr.get());
        }


    }

    function(function && other)
    {
        std::swap(other.invoke_f, invoke_f);
        std::swap(other.construct_f, construct_f);
        std::swap(other.destroy_f, destroy_f);
        std::swap(other.data_size, data_size);
        std::swap(other.data_ptr, data_ptr);
    }

    function * operator = (const function & other)
    {
        if (data_ptr != nullptr) 
        {
            this->destroy_f(this->data_ptr.get());
        }
        invoke_f = other.invoke_f;
        construct_f = other.construct_f;
        destroy_f = other.destroy_f;
        data_size = other.data_size;
        this->data_ptr.reset(new char[this->data_size]);
        this->construct_f(this->data_ptr.get(), other.data_ptr.get());
        return this;
    }


    function * operator = (function && other)
    {
        std::swap(other.invoke_f, invoke_f);
        std::swap(other.construct_f, construct_f);
        std::swap(other.destroy_f, destroy_f);
        std::swap(other.data_size, data_size);
        std::swap(other.data_ptr, data_ptr);
        return this;
    }

    template <typename Functor>
    function * operator = (Functor && func)
    {
        if (data_ptr != nullptr) 
        {
            this->destroy_f(this->data_ptr.get());
            data_ptr = nullptr;
        }
        invoke_f = reinterpret_cast<invoke_fn_t>(invoke_fn<Functor>);
        construct_f = reinterpret_cast<construct_fn_t>(construct_fn<Functor>);
        destroy_f = reinterpret_cast<destroy_fn_t>(destroy_fn<Functor>);
        data_size = sizeof(Functor);        
        data_ptr.reset(new char[sizeof(Functor)]);

        this->construct_f(this->data_ptr.get(), reinterpret_cast<char*>(&func));
        return this;
    }

    ~function()
    {
        if (data_ptr != nullptr) 
        {
            this->destroy_f(this->data_ptr.get());
        }
    }

    R operator()(Args&&... args)
    {
        return this->invoke_f(this->data_ptr.get(), std::forward<Args>(args)...);
    }
};

// int main()
// {
//     int i = 0;
//     function<void(std::string const &)> fn = [&](std::string const& s)
//     {
//         std::cout << ++i << ". " << s << std::endl;
//     };
//     fn("first"); 

//     function<void(std::string const &)> ffn = [&] (std::string const& s)
//     {
//         std::cout << *s.begin() << std::endl;
//     };

//     auto fun = [&](std::string const& s)
//     {
//         std::cout << ++i << ". " << s << std::endl;
//     };

//     fn = [&](std::string const& s)
//     {
//         std::cout << ++i << ". " << s << std::endl;
//     };

//     fn("second");

//     ffn("123");                                  

//     ::function<void(std::string const&)> f(fn);
//     f("third");                                    

//     ::function<void(std::string const&)> g(f);
//     f("forth - f");                                
//     g("forth - g");                                

//     std::string x("xxxx");
//     ::function<void()> h([x]() { std::cout << x << std::endl; });
//     h();

//     ::function<void()> k(h);
//     k();
//     return 0;
// }