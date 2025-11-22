#pragma once

#include <fsm/core/domain.hpp>
#include <fsm/meta.hpp>

namespace fsm {
    namespace {
        template <IsDomain Dom> struct GraphBuilder {
            using domain      = Dom;
            using states      = typename domain::states;
            using events      = typename domain::events;
            using transitions = typename domain::transitions;

            static constexpr size_t n_events = std::tuple_size<events>();
            static constexpr size_t n_states = std::tuple_size<states>();

            using index_type  = std::size_t;
            using row_type    = std::array<index_type, n_events>;
            using matrix_type = std::array<row_type, n_states>;

            template <typename Trans> static constexpr void add_transition(matrix_type& out, bool& valid) {
                using from  = typename Trans::from;
                using to    = typename Trans::to;
                using event = typename Trans::event;

                constexpr auto i = domain::template get_index<from>();
                constexpr auto j = domain::template get_index<event>();
                constexpr auto k = domain::template get_index<to>();

                if (out[i][j] != meta::npos) {
                    valid = false;
                }

                out[i][j] = k;
            }

            template <std::size_t... Is> static constexpr matrix_type build(std::index_sequence<Is...> indices) {
                std::ignore = indices;

                matrix_type out{};
                for (auto& r : out) {
                    r.fill(meta::npos);
                }

                bool valid = true;
                (add_transition<std::tuple_element_t<Is, transitions>>(out, valid), ...);

                if (!valid) {
                    for (auto& r : out) {
                        r.fill(meta::npos);
                    }
                }

                return out;
            }
        };
    }  // namespace

    template <IsDomain Dom> struct StateGraph {
        using domain = Dom;

        using graph_builder = GraphBuilder<domain>;
        using states        = typename domain::states;
        using events        = typename domain::events;
        using transitions   = typename domain::transitions;

        static constexpr size_t n_events = std::tuple_size<events>();
        static constexpr size_t n_states = std::tuple_size<states>();

        using index_type  = std::size_t;
        using row_type    = std::array<index_type, n_events>;
        using matrix_type = std::array<row_type, n_states>;

        static constexpr matrix_type adjacency_matrix = GraphBuilder<Dom>::build(std::make_index_sequence<std::tuple_size_v<transitions>>{});
        static constexpr bool        is_valid_graph   = GraphBuilder<Dom>::is_valid_graph(adjacency_matrix);

        static constexpr bool valid_transition(size_t from, size_t event) {
            return (adjacency_matrix[from][event] != meta::npos) && (adjacency_matrix[from][event] != from);
        }

        template <IsState<Dom> From, IsEvent<Dom> Event> static constexpr bool valid_transition() {
            size_t from  = domain::template get_state_index<From>();
            size_t event = domain::template get_event_index<Event>();
            return valid_transition(from, event);
        }

        static constexpr size_t next_state(size_t from, size_t event) {
            return valid_transition(from, event) ? adjacency_matrix[from][event] : meta::npos;
        }

        template <IsState<Dom> From, IsEvent<Dom> Event> static constexpr size_t next_state() {
            size_t from  = domain::template get_state_index<From>();
            size_t event = domain::template get_event_index<Event>();
            return next_state(from, event);
        }
    };

    template <typename T> struct is_graph : std::false_type {};
    template <typename Dom> struct is_graph<StateGraph<Dom>> : std::true_type {};
    template <typename T> static constexpr bool is_graph_v = is_graph<T>::value;

    template <typename T>
    concept IsGraph = is_graph_v<T>;

    template <typename S, IsGraph Graph>
        requires(IsState<typename Graph::domain, S>)
    consteval size_t count_next_states() {
        using domain     = typename Graph::domain;
        using next_array = Graph::row_type;

        constexpr auto       cur         = domain::template get_index<S>();
        constexpr next_array next_states = Graph::adjacency_matrix[cur];

        size_t count = 0;
        for (size_t i = 0; i < next_states.size(); ++i) {
            if (next_states[i] != meta::npos) {
                count += 1;
            }
        }
        return count;
    }

    template <typename S, IsGraph Graph>
        requires(IsState<typename Graph::domain, S>)
    constexpr auto next_indices() {
        using domain       = typename Graph::domain;
        constexpr auto cur = domain::template get_index<S>();
        return Graph::adjacency_matrix[cur];
    }

    template <typename S, IsGraph Graph>
        requires(IsState<typename Graph::domain, S>)
    constexpr auto get_next_states_variant() {
        using domain               = typename Graph::domain;
        constexpr auto cur         = domain::template get_index<S>();
        constexpr auto next_states = Graph::adjacency_matrix[cur];
        constexpr auto out_size    = count_next_states<Graph, S>();

        using out_type  = std::pair<typename domain::events_var, typename domain::states_var>;
        using out_array = std::array<out_type, out_size>;

        out_array out{};
        size_t    i = 0;
        for (size_t j = 0; j < out.size(); ++j) {
            out[i] = {domain::event_from_index(j), domain::state_from_index(next_states[j])};
            ++i;
        }

        return out;
    }
};  // namespace fsm
