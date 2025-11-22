#pragma once

#include <fsm/core.hpp>
#include <fsm/meta.hpp>

namespace fsm {
    template <typename CurState, typename... Ts>
        requires(TransitionLike<Ts> && ...)
    struct FSM {
        using domain   = Domain<Ts...>;
        using graph    = StateGraph<domain>;
        using cur_type = CurState;
        static_assert(domain::template is_valid_state<cur_type>());

        static constexpr auto next_bitmap = next_indices<cur_type, graph>();

        size_t cur = domain::template get_index<cur_type>();

        template <typename Event>
            requires(IsEvent<domain, Event>)
        static consteval bool valid_event() {
            constexpr auto event_id = domain::template get_index<Event>();
            return (next_bitmap[event_id] != meta::npos);
        }

        template <typename Event>
            requires(IsEvent<domain, Event>)
        static constexpr auto next() -> decltype(auto) {
            static_assert(valid_event<Event>());

            constexpr auto event_id = domain::template get_index<Event>();
            constexpr auto next_id  = next_bitmap[event_id];

            static_assert(next_id != meta::npos, "No transition for this event");

            using next_state = typename domain::template state_at<next_id>;

            return FSM<next_state, Ts...>();
        }
    };

};  // namespace fsm
