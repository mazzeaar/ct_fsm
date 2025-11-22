#pragma once

#include <fsm/meta/contains_type.hpp>
#include <type_traits>

namespace fsm::meta {
    template <typename T, typename U> struct is_disjoint : std::true_type {};

    template <template <typename...> typename Tuple> struct is_disjoint<Tuple<>, Tuple<>> : std::true_type {};
    template <template <typename...> typename Tuple, typename... Ts> struct is_disjoint<Tuple<Ts...>, Tuple<>> : std::true_type {};
    template <template <typename...> typename Tuple, typename... Ts> struct is_disjoint<Tuple<>, Tuple<Ts...>> : std::true_type {};

    template <template <typename...> typename Tuple, typename... Ts, typename... Us>
    struct is_disjoint<Tuple<Ts...>, Tuple<Us...>> : std::bool_constant<not(contains_type_v<Ts, Tuple<Us...>> || ...)> {};

    template <typename T, typename U> inline constexpr bool tuples_disjoint_v = is_disjoint<T, U>::value;
}  // namespace fsm::meta
