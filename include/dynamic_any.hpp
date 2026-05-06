#pragma once

#include <cstdio>
#include <memory>
#include <meta>
#include <type_traits>
#include <typeinfo>

namespace dynamic_any {

class any final {
private:
    class any_base {
    public:
        virtual ~any_base() = default;
        virtual void *cast(const std::type_info &ty) = 0;
        virtual const void *cast(const std::type_info &ty) const = 0;
    };

    template <typename T>
    class any_impl final : public any_base {
    public:
        template <typename... Args>
        any_impl(Args &&...args) : m_value{std::forward<T>(args)...}
        {
        }
        ~any_impl() override = default;
        void *cast(const std::type_info &ty) override
        {
            if (is_derived_from_type_info<T>(ty)) {
                return static_cast<void *>(&m_value);
            }

            return nullptr;
        }
        const void *cast(const std::type_info &ty) const override
        {
            if (is_derived_from_type_info<T>(ty)) {
                return static_cast<const void *>(&m_value);
            }

            return nullptr;
        }

    private:
        template <typename Derived>
        static bool is_derived_from_type_info(const std::type_info &ty)
        {
            if (ty == typeid(Derived)) {
                return true;
            }

            if constexpr (std::is_class_v<Derived>) {
                template for (constexpr auto base :
                              std::define_static_array(std::meta::bases_of(
                                  ^^Derived,
                                  std::meta::access_context::current())))
                {
                    constexpr auto base_ty = std::meta::type_of(base);
                    if (is_derived_from_type_info<typename[:base_ty:]>(ty)) {
                        return true;
                    }
                }
            }

            return false;
        }

        T m_value;
    };

public:
    constexpr any() noexcept : m_ptr{nullptr}
    {
    }

    any(any &&other) noexcept : m_ptr{std::move(other.m_ptr)}
    {
    }

    template <class ValueType, class... Args>
    explicit any(std::in_place_type_t<ValueType>, Args &&...args)
        : m_ptr{std::make_unique<any_impl<ValueType>>(
              std::forward<Args>(args)...)}
    {
    }

    template <class ValueType, class U, class... Args>
    explicit any(std::in_place_type_t<ValueType>, std::initializer_list<U> il,
                 Args &&...args)
        : m_ptr{std::make_unique<any_impl<ValueType>>(
              il, std::forward<Args>(args)...)}
    {
    }

    any &operator=(any &&other) noexcept
    {
        m_ptr = std::move(other.m_ptr);
        return *this;
    }

    template <typename T>
    bool is() const
    {
        return cast<T>() != nullptr;
    }

    template <typename T>
    T *cast()
    {
        return reinterpret_cast<T *>(m_ptr->cast(typeid(T)));
    }

    template <typename T>
    const T *cast() const
    {
        return reinterpret_cast<const T *>(m_ptr->cast(typeid(T)));
    }

private:
    std::unique_ptr<any_base> m_ptr;
};

template <class T, class... Args>
any make_any(Args &&...args)
{
    return any(std::in_place_type<T>, std::forward<Args>(args)...);
}

template <class T, class U, class... Args>
any make_any(std::initializer_list<U> il, Args &&...args)
{
    return any(std::in_place_type<T>, il, std::forward<Args>(args)...);
}

}  // namespace dynamic_any
