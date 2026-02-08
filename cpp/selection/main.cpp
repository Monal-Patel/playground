#include <iostream>

// void foo_impl(std::true_type) {
//     std::cout << "Option 1 \n" ;
// }
// void foo_impl(std::false_type) {
//     std::cout << "Option 2 \n" ;
// }

// template<class T>
// void flux()
// {
//    foo_impl(std::is_abstract<T>());
// };

// int main() {
//     flux <std::true_type()> ();
//   return 0;
// }

// Lets try use classes instead to branch instead of types
class Central {
    public:
        Central() {
            std::cout << "Central constructor \n";
        }
        ~Central() {
            std::cout << "Central destructor \n";
        }
};      

class Riemann {
    public:
        Riemann() {
            std::cout << "Riemann constructor \n";
        }
        ~Riemann() {
            std::cout << "Riemann destructor \n";
        }
};      

// explicit_specialization.cpp
template<typename T> void flux()
{
    std::cout << "Generic version\n";
};

// Explicit specialization of flux with 'char' with the
// template argument explicitly specified:
//
template<> void flux<Central>()
{
    std::cout << "Central version\n";
}

template<> void flux<Riemann>()
{
    std::cout << "Riemann version\n";
}


int main()
{

    flux<void>();

    constexpr int scheme = 0;

    // switch (scheme)
    // {
    // case 0:
    //     using chosen_scheme = Central;
    //     break;
    // case 1:
    //     using chosen_scheme = Riemann;
    //     break;
    // default:
    //     using chosen_scheme = Riemann;
    //     break;
    // }

    using chosen_scheme = Riemann;
    flux<chosen_scheme>(); // calls the explicit specialization

    return 0;
}