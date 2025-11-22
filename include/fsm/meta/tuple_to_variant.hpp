#pragma once

#include <fsm/meta/contains_type.hpp>
#include <tuple>
#include <variant>

namespace fsm::meta {
    template <typename T> struct tuple_to_variant;

    template <typename... Ts> struct tuple_to_variant<std::tuple<Ts...>> {
        using type = std::variant<Ts...>;
    };

    template <typename T> using tuple_to_variant_t = typename tuple_to_variant<T>::type;
}  // namespace fsm::meta
