#pragma once

#include <fsm/meta/contains_type.hpp>
#include <type_traits>

namespace fsm::meta {
    namespace detail {
        template <class Keep, class Rest> struct unique_types_impl;

        template <template <typename...> class Tuple, typename... Kept> struct unique_types_impl<Tuple<Kept...>, Tuple<>> {
            using type = Tuple<Kept...>;
        };

        template <template <typename...> class Tuple, typename T, typename... Ts> struct unique_types_impl<Tuple<>, Tuple<T, Ts...>> {
            using next_keep = Tuple<T>;
            using type      = typename unique_types_impl<next_keep, Tuple<Ts...>>::type;
        };

        template <template <typename...> class Tuple, typename... Kept, typename T, typename... Ts>
        struct unique_types_impl<Tuple<Kept...>, Tuple<T, Ts...>> {
            using prev      = Tuple<Kept...>;
            using next_keep = std::conditional_t<contains_type_v<T, prev>, prev, Tuple<Kept..., T>>;
            using type      = typename unique_types_impl<next_keep, Tuple<Ts...>>::type;
        };
    }  // namespace detail

    template <class Tuple> struct type_set;
    template <template <typename...> class Tuple, typename... Ts> struct type_set<Tuple<Ts...>> {
        using type = typename detail::unique_types_impl<Tuple<>, Tuple<Ts...>>::type;
    };
    template <typename Tuple> using type_set_t = typename type_set<Tuple>::type;

    template <typename T> struct is_type_set : std::false_type {};

    template <template <typename...> class Tuple, typename T, typename... Ts>
    struct is_type_set<Tuple<T, Ts...>> : std::bool_constant<((not std::is_same_v<T, Ts>) && ...)> {};

    template <typename T> static constexpr bool is_type_set_v = is_type_set<T>::value;
}  // namespace fsm::meta
