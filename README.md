# dynamic_any cast in C++26 using reflection

## What is this?

This is an experiment that allows wrapping an object in a pointer that can be dynamically casted to
a superclass. In other words, it allows this:

```cpp
dynamic_any::any value = dynamic_any::make_any<MyDerivedClass>();

MyDerivedClass *valid_ptr = value.cast<MyDerivedClass>();
MyBaseClass *other_valid_ptr = value.cast<MyBaseClass>();
```

Note that `std::any` cannot do this, because it would only allow casting to `MyDerivedClass` and
not to `MyBaseClass`.

## How does this work?

The implementation is based in a `is_derived_from_type_info` function that looks like this:

```cpp
template <typename Derived>
bool is_derived_from_type_info(const std::type_info &ty);
```

This function can, AFAICT, only be implemented using reflection (assuming `Derived` is an arbitrary
type). With reflection we recursively call `is_derived_from_type_info` on the base classes of
`Derived`, until we find a match.

## Compiling

This needs C++26 and reflection support in your compiler. I use GCC 16. If you don't want to
install it in your system, you can use Docker to run the example:

```bash
docker build -t dynamic_any_cast_example -f Dockerfile.example .
docker run --rm -it dynamic_any_cast_example
```
