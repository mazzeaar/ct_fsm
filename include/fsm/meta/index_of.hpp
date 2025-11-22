#pragma once

#include <cstddef>
#include <fsm/meta/type_set.hpp>
#include <type_traits>

namespace fsm::meta {
    inline constexpr size_t npos = static_cast<size_t>(-1);

    template <typename T, typename Tuple> struct index_of {
        static constexpr size_t value = npos;
    };

    template <template <typename...> class Tuple, typename T, typename U, typename... Us> struct index_of<T, Tuple<U, Us...>> {
       private:
        static constexpr size_t sub        = index_of<T, Tuple<Us...>>::value;
        static constexpr size_t rest_value = (sub == npos) ? npos : sub + 1;

       public:
        static constexpr size_t value = std::is_same_v<T, U> ? 0 : rest_value;
    };

    template <typename T, typename Tuple>
        requires(is_type_set_v<Tuple>)
    inline constexpr size_t index_of_v = index_of<T, Tuple>::value;
}  // namespace fsm::meta
