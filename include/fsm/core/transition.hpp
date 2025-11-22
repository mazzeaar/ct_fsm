#pragma once

#include <fsm/meta.hpp>
#include <tuple>

namespace fsm {
    template <typename From, typename To, typename Event> struct Transition {
        using from  = From;
        using to    = To;
        using event = Event;
    };

    template <typename T>
    concept TransitionLike = requires {
        typename T::from;
        typename T::to;
        typename T::event;
    };

    template <TransitionLike...> struct flatten_transition;

    template <TransitionLike T> struct flatten_transition<T> {
        using next   = flatten_transition<>;
        using states = std::tuple<typename T::from, typename T::to>;
        using events = std::tuple<typename T::event>;
    };

    template <TransitionLike T, TransitionLike... Rest> struct flatten_transition<T, Rest...> {
        using next   = flatten_transition<Rest...>;
        using states = meta::concatenate_t<std::tuple<typename T::from, typename T::to>, typename next::states>;
        using events = meta::concatenate_t<std::tuple<typename T::event>, typename next::events>;
    };
}  // namespace fsm
