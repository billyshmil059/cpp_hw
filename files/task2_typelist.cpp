#include <type_traits>
#include <cstddef>

template <class... Ts>
struct TypeList {};

namespace detail {

    template <class L> struct size;
    template <class... Ts>
    struct size<TypeList<Ts...>> {
        static constexpr std::size_t value = sizeof...(Ts);
    };

    template <std::size_t I, class L> struct at;
    template <std::size_t I, class H, class... T>
    struct at<I, TypeList<H, T...>> : at<I - 1, TypeList<T...>> {};
    template <class H, class... T>
    struct at<0, TypeList<H, T...>> { using type = H; };

    template <class X, class L> struct contains;
    template <class X>
    struct contains<X, TypeList<>> : std::false_type {};
    template <class X, class H, class... T>
    struct contains<X, TypeList<H, T...>>
        : std::conditional_t<std::is_same_v<X, H>, std::true_type, contains<X, TypeList<T...>>> {};

    template <class X, class L> struct index_of;
    template <class X, class... T>
    struct index_of<X, TypeList<X, T...>> {
        static constexpr std::size_t value = 0;
    };
    template <class X, class H, class... T>
    struct index_of<X, TypeList<H, T...>> {
        static constexpr std::size_t value = 1 + index_of<X, TypeList<T...>>::value;
    };

    template <class X, class L> struct push_back;
    template <class X, class... Ts>
    struct push_back<X, TypeList<Ts...>> { using type = TypeList<Ts..., X>; };

    template <class X, class L> struct push_front;
    template <class X, class... Ts>
    struct push_front<X, TypeList<Ts...>> { using type = TypeList<X, Ts...>; };

}

template <class L>                 struct Size       : detail::size<L> {};
template <std::size_t I, class L>  struct At         : detail::at<I, L> {};
template <class X, class L>        struct Contains   : detail::contains<X, L> {};
template <class X, class L>        struct IndexOf    : detail::index_of<X, L> {};
template <class X, class L>        struct PushBack   : detail::push_back<X, L> {};
template <class X, class L>        struct PushFront  : detail::push_front<X, L> {};


int main() {
    using L = TypeList<int, double, char>;

    static_assert(Size<L>::value == 3);
    static_assert(Size<TypeList<>>::value == 0);

    static_assert(std::is_same_v<At<0, L>::type, int>);
    static_assert(std::is_same_v<At<1, L>::type, double>);
    static_assert(std::is_same_v<At<2, L>::type, char>);

    static_assert(Contains<int,   L>::value);
    static_assert(Contains<char,  L>::value);
    static_assert(!Contains<float, L>::value);

    static_assert(IndexOf<int,    L>::value == 0);
    static_assert(IndexOf<double, L>::value == 1);
    static_assert(IndexOf<char,   L>::value == 2);

    static_assert(std::is_same_v<PushBack<float, L>::type,  TypeList<int, double, char, float>>);
    static_assert(std::is_same_v<PushFront<float, L>::type, TypeList<float, int, double, char>>);
}
