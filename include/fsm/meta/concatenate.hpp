#pragma once

namespace fsm::meta {
    template <typename T, typename U> struct concatenate;

    template <template <typename...> class Tuple, typename... Ts, typename... Us> struct concatenate<Tuple<Ts...>, Tuple<Us...>> {
        using value = Tuple<Ts..., Us...>;
    };

    template <typename T, typename U> using concatenate_t = typename concatenate<T, U>::value;
}  // namespace fsm::meta
