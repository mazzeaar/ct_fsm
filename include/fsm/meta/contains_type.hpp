#pragma once

#include <type_traits>

namespace fsm::meta {
    template <typename T, typename Tuple> struct contains_type;

    template <typename T> struct contains_type<T, void> : std::false_type {};

    template <template <typename...> typename Tuple, typename T, typename U>
    struct contains_type<T, Tuple<U>> : std::bool_constant<std::is_same_v<T, U>> {};

    template <template <typename...> typename Tuple, typename T, typename U, typename... Us>
    struct contains_type<T, Tuple<U, Us...>> : std::bool_constant<std::is_same_v<T, U> || contains_type<T, Tuple<Us...>>::value> {};

    template <typename T, typename Tuple> inline constexpr bool contains_type_v = contains_type<T, Tuple>::value;

    template <typename T, typename Tuple>
    concept ContainsType = contains_type_v<T, Tuple>;
}  // namespace fsm::meta
