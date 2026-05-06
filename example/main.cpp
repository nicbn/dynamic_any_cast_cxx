#include <dynamic_any.hpp>

struct MyBaseClass {};

struct MyDerivedClass : public MyBaseClass {};

struct UnrelatedClass {};

int main()
{
    dynamic_any::any value = dynamic_any::make_any<MyDerivedClass>();

    std::printf("%p\n", value.cast<MyDerivedClass>());
    std::printf("%p\n", value.cast<MyBaseClass>());
    std::printf("%p\n", value.cast<UnrelatedClass>());

    return 0;
}
