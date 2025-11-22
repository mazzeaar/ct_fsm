#pragma once

#include <fsm/core/transition.hpp>
#include <fsm/meta.hpp>
#include <tuple>
#include <utility>
#include <variant>

namespace fsm {
    template <TransitionLike... Ts> struct Domain {
        using flat        = flatten_transition<Ts...>;
        using transitions = meta::type_set_t<std::tuple<Ts...>>;
        using states      = meta::type_set_t<typename flat::states>;
        using events      = meta::type_set_t<typename flat::events>;

        using states_var = meta::tuple_to_variant_t<states>;
        using events_var = meta::tuple_to_variant_t<events>;

        static constexpr size_t n_events = std::tuple_size_v<events>;
        static constexpr size_t n_states = std::tuple_size_v<states>;

        template <size_t I> using state_at = std::tuple_element_t<I, states>;
        template <size_t I> using event_at = std::tuple_element_t<I, events>;

        static constexpr bool is_valid_event_index(size_t i) { return i < n_events; }

        static constexpr bool is_valid_state_index(size_t i) { return i < n_states; }

        template <typename E> static consteval bool is_valid_event() { return meta::contains_type_v<E, events> && !meta::contains_type_v<E, states>; }

        template <typename S> static consteval bool is_valid_state() { return meta::contains_type_v<S, states> && !meta::contains_type_v<S, events>; }

       private:
        // exactly one of {state,event}
        template <typename T> static consteval bool is_valid_type() {
            constexpr bool is_state = is_valid_state<T>();
            return is_valid_event<T>() ? (!is_state) : is_state;
        }

        // exactly {state, state, event}
        template <typename Tr> static consteval bool is_valid_transition_type() {
            using From  = typename Tr::from;
            using To    = typename Tr::to;
            using Event = typename Tr::event;
            return is_valid_state<From>() && is_valid_state<To>() && is_valid_event<Event>();
        }

        static consteval bool check_all_transitions() { return (is_valid_transition_type<Ts>() && ...); }

        template <size_t... Is> static constexpr states_var state_from_index_impl(size_t i, std::index_sequence<Is...> /*unused*/) {
            states_var result{};
            ((i == Is ? (void) (result = states_var{std::in_place_type<state_at<Is>>}) : (void) 0), ...);
            return result;
        }

        template <size_t... Is> static constexpr events_var event_from_index_impl(size_t i, std::index_sequence<Is...> /*unused*/) {
            events_var result{};
            ((i == Is ? (void) (result = events_var{std::in_place_type<event_at<Is>>}) : (void) 0), ...);
            return result;
        }

        template <size_t... Is> static consteval bool check_state_index_roundtrip_impl(std::index_sequence<Is...> /*unused*/) {
            return ((get_index<state_at<Is>>() == Is) && ...);
        }

        static consteval bool check_state_index_roundtrip() { return check_state_index_roundtrip_impl(std::make_index_sequence<n_states>{}); }

        template <size_t... Is> static consteval bool check_event_index_roundtrip_impl(std::index_sequence<Is...> /*unused*/) {
            return ((get_index<event_at<Is>>() == Is) && ...);
        }

        static consteval bool check_event_index_roundtrip() { return check_event_index_roundtrip_impl(std::make_index_sequence<n_events>{}); }

        template <size_t... Is> static consteval bool check_state_variant_roundtrip_impl(std::index_sequence<Is...> /*unused*/) {
            return ((std::holds_alternative<state_at<Is>>(state_from_index(Is))) && ...);
        }

        static consteval bool check_state_variant_roundtrip() { return check_state_variant_roundtrip_impl(std::make_index_sequence<n_states>{}); }

        template <size_t... Is> static consteval bool check_event_variant_roundtrip_impl(std::index_sequence<Is...> /*unused*/) {
            return ((std::holds_alternative<event_at<Is>>(event_from_index(Is))) && ...);
        }

        static consteval bool check_event_variant_roundtrip() { return check_event_variant_roundtrip_impl(std::make_index_sequence<n_events>{}); }

       public:
        static constexpr states_var state_from_index(size_t i) { return state_from_index_impl(i, std::make_index_sequence<n_states>{}); }

        static constexpr events_var event_from_index(size_t i) {
            return event_from_index_impl(i, std::make_index_sequence<n_events>{});  // <- fixed n_events
        }

        template <typename T>
            requires(is_valid_type<T>())
        static constexpr bool is_valid_index(size_t i) {
            if constexpr (is_valid_event<T>()) {
                return is_valid_event_index(i);
            } else {
                return is_valid_state_index(i);
            }
        }

        template <typename T>
            requires(is_valid_type<T>())
        static consteval size_t get_index() {
            if constexpr (is_valid_event<T>()) {
                return meta::index_of_v<T, events>;
            } else {
                return meta::index_of_v<T, states>;
            }
        }

        static constexpr bool disjoint_states_events     = meta::tuples_disjoint_v<events, states>;
        static constexpr bool all_transitions_well_typed = check_all_transitions();

        static constexpr bool state_index_roundtrip_ok   = check_state_index_roundtrip();
        static constexpr bool event_index_roundtrip_ok   = check_event_index_roundtrip();
        static constexpr bool state_variant_roundtrip_ok = check_state_variant_roundtrip();
        static constexpr bool event_variant_roundtrip_ok = check_event_variant_roundtrip();

        static_assert(disjoint_states_events, "Domain error: states and events must be disjoint.");
        static_assert(n_states > 0, "Domain error: must have at least one state.");
        static_assert(n_events > 0, "Domain error: must have at least one event.");
        static_assert(all_transitions_well_typed, "Domain error: some Transition<from,to,event> uses an invalid state/event.");
        static_assert(state_index_roundtrip_ok, "Domain error: state type -> index -> type roundtrip broken.");
        static_assert(event_index_roundtrip_ok, "Domain error: event type -> index -> type roundtrip broken.");
        static_assert(state_variant_roundtrip_ok, "Domain error: state index -> variant(type) roundtrip broken.");
        static_assert(event_variant_roundtrip_ok, "Domain error: event index -> variant(type) roundtrip broken.");
    };

    template <typename T> struct is_domain : std::false_type {};
    template <typename... Ts> struct is_domain<Domain<Ts...>> : std::true_type {};
    template <typename T> inline constexpr bool is_domain_v = is_domain<T>::value;

    template <typename Events, typename States>
    concept DisjointEventsAndStates = meta::tuples_disjoint_v<Events, States>;

    template <typename T>
    concept IsDomain = is_domain_v<T> && DisjointEventsAndStates<typename T::events, typename T::states> && T::all_transitions_well_typed;

    template <typename Dom, typename T>
    concept IsEvent = IsDomain<Dom> && Dom::template is_valid_event<T>();

    template <typename Dom, typename T>
    concept IsState = IsDomain<Dom> && Dom::template is_valid_state<T>();

}  // namespace fsm

// ================================================================
// ================================================================
// ================================================================
// ================ move this to unit tests
// ================================================================
// ================================================================
// ================================================================
namespace {  // sanity check
    // --- events
    struct ToggleOn {};
    struct ToggleOff {};

    // --- states
    struct On {};
    struct Off {};
    struct Explode {};

    // --- transitions
    using T1           = fsm::Transition<On, Off, ToggleOff>;
    using T2           = fsm::Transition<Off, On, ToggleOn>;
    using T3           = fsm::Transition<On, Explode, ToggleOn>;
    using T4           = fsm::Transition<Off, Explode, ToggleOff>;
    using T4_duplicate = fsm::Transition<Off, Explode, ToggleOff>;  // duplicate

    using domain = fsm::Domain<T1, T2, T3, T4, T4_duplicate>;

    static_assert(fsm::IsDomain<domain>);               // valid domain
    static_assert(domain::disjoint_states_events);      // states and events are disjoint
    static_assert(domain::all_transitions_well_typed);  // only valid transitions (state, state, event)

    static_assert(std::tuple_size_v<typename domain::transitions> == 4);  // no duplicate transitions
    static_assert(domain::n_events == 2);                                 // no duplicate events
    static_assert(domain::n_states == 3);                                 // no duplicate states

    static_assert(fsm::IsEvent<domain, ToggleOn> && !fsm::IsState<domain, ToggleOn>);    // sane events
    static_assert(fsm::IsEvent<domain, ToggleOff> && !fsm::IsState<domain, ToggleOff>);  // sane events

    static_assert(fsm::IsState<domain, On> && !fsm::IsEvent<domain, On>);            // sane states
    static_assert(fsm::IsState<domain, Off> && !fsm::IsEvent<domain, Off>);          // sane states
    static_assert(fsm::IsState<domain, Explode> && !fsm::IsEvent<domain, Explode>);  // sane states

    static_assert(domain::template get_index<On>() != fsm::meta::npos);                                // valid index
    static_assert(domain::template get_index<On>() != domain::template get_index<Off>());              // unique index
    static_assert(domain::template get_index<On>() != domain::template get_index<Explode>());          // unique index
    static_assert(domain::template get_index<Off>() != fsm::meta::npos);                               // valid index
    static_assert(domain::template get_index<Off>() != domain::template get_index<Explode>());         // unique index
    static_assert(domain::template get_index<Explode>() != fsm::meta::npos);                           // valid index
    static_assert(domain::template get_index<ToggleOn>() != fsm::meta::npos);                          // valid index
    static_assert(domain::template get_index<ToggleOn>() != domain::template get_index<ToggleOff>());  // unique index
    static_assert(domain::template get_index<ToggleOff>() != fsm::meta::npos);                         // valid index
}  // namespace

namespace {  // chatgpt sanity check
    using namespace fsm;

    //
    // Complex sanity-check FSM
    //

    // -------- events --------
    struct PowerOnEvt {};
    struct PowerOffEvt {};
    struct BootOkEvt {};
    struct BootFailEvt {};
    struct FatalErrorEvt {};
    struct PauseEvt {};
    struct ResumeEvt {};
    struct EnterMaintenanceEvt {};
    struct ExitMaintenanceEvt {};
    struct RecoverSoftEvt {};
    struct LockoutEvt {};
    struct ResetEvt {};
    struct ShutdownCompleteEvt {};
    struct WatchdogTimeoutEvt {};

    // -------- states --------
    struct PoweredOff {};
    struct Starting {};
    struct InitializingIO {};
    struct Running {};
    struct Paused {};
    struct ErrorSoft {};
    struct ErrorHard {};
    struct ShuttingDown {};
    struct Maintenance {};
    struct LockedOut {};

    // -------- transitions --------
    // Power-up sequence
    using CT1 = Transition<PoweredOff, Starting, PowerOnEvt>;
    using CT2 = Transition<Starting, InitializingIO, BootOkEvt>;
    using CT3 = Transition<Starting, ErrorSoft, BootFailEvt>;
    using CT4 = Transition<Starting, ErrorHard, FatalErrorEvt>;

    // Initialization phase
    using CT5 = Transition<InitializingIO, Running, BootOkEvt>;
    using CT6 = Transition<InitializingIO, ErrorSoft, BootFailEvt>;
    using CT7 = Transition<InitializingIO, ErrorHard, FatalErrorEvt>;

    // Normal operation / pause / maintenance
    using CT8 = Transition<Running, Paused, PauseEvt>;
    using CT9 = Transition<Paused, Running, ResumeEvt>;

    using CT10 = Transition<Running, Maintenance, EnterMaintenanceEvt>;
    using CT11 = Transition<Maintenance, Running, ExitMaintenanceEvt>;

    // Power-off from various states
    using CT12 = Transition<Running, ShuttingDown, PowerOffEvt>;
    using CT13 = Transition<Paused, ShuttingDown, PowerOffEvt>;
    using CT14 = Transition<Maintenance, ShuttingDown, PowerOffEvt>;
    using CT15 = Transition<ErrorSoft, ShuttingDown, PowerOffEvt>;

    // Shutdown completion
    using CT16 = Transition<ShuttingDown, PoweredOff, ShutdownCompleteEvt>;

    // Error handling
    using CT17 = Transition<Running, ErrorSoft, WatchdogTimeoutEvt>;
    using CT18 = Transition<ErrorSoft, Running, RecoverSoftEvt>;

    using CT19 = Transition<ErrorHard, LockedOut, LockoutEvt>;
    using CT20 = Transition<LockedOut, PoweredOff, ResetEvt>;

    // Escalation paths
    using CT21 = Transition<ErrorSoft, ErrorHard, FatalErrorEvt>;
    using CT22 = Transition<Running, ErrorHard, FatalErrorEvt>;

    // Duplicates to test unique transition filtering
    using CT23 = Transition<Running, Paused, PauseEvt>;                      // dup of CT8
    using CT24 = Transition<ShuttingDown, PoweredOff, ShutdownCompleteEvt>;  // dup of CT16

    // Weird self-loop
    using CT25 = Transition<PoweredOff, PoweredOff, PowerOffEvt>;

    using complex_domain = Domain<CT1, CT2, CT3, CT4, CT5, CT6, CT7, CT8, CT9, CT10, CT11, CT12, CT13, CT14, CT15, CT16, CT17, CT18, CT19, CT20, CT21,
                                  CT22, CT23, CT24, CT25>;

    /*
        Rough shape (ignoring some error paths):

            PowerOnEvt
        PoweredOff  -------->  Starting  --BootOkEvt--> InitializingIO --BootOkEvt--> Running
            ^   ^                  |   \                     |  \                         |
            |   |                  |    \ BootFailEvt        |   \ BootFailEvt           |
            |   |                  |     v                   |    v                      |
            |   |                  |   ErrorSoft <-----------+  ErrorSoft                |
            |   |                  |     |   \                  |   \ RecoverSoftEvt     |
            |   |                  |     |    \ FatalErrorEvt   |                        |
            |   |                  |     v     v                |                        |
            |   |                  |   ErrorHard --> LockedOut --ResetEvt--> PoweredOff |
            |   |                  |                                  ^                 |
            |   |                  |                                  |                 |
            |   |                  +--FatalErrorEvt-------------------+                 |
            |   |                                                                       |
            |   +--------------------------- ShutdownCompleteEvt <--- ShuttingDown <----+
            |
            +--- PoweredOff --PowerOffEvt--> PoweredOff (CT25)

        From Running:
            PauseEvt           -> Paused
            EnterMaintenance   -> Maintenance
            WatchdogTimeoutEvt -> ErrorSoft
            FatalErrorEvt      -> ErrorHard
            PowerOffEvt        -> ShuttingDown

        Paused / Maintenance:
            ResumeEvt          -> Running
            ExitMaintenanceEvt -> Running
            PowerOffEvt        -> ShuttingDown
    */

    // ---------- static asserts for complex_domain ----------

    // domain sanity
    static_assert(IsDomain<complex_domain>);
    static_assert(complex_domain::disjoint_states_events);
    static_assert(complex_domain::all_transitions_well_typed);

    // dedup checks: 25 declared transitions, but 2 are duplicates (CT8/CT23, CT16/CT24)
    static_assert(std::tuple_size_v<typename complex_domain::transitions> == 23);

    // 10 unique states
    static_assert(complex_domain::n_states == 10);

    // 14 unique events
    static_assert(complex_domain::n_events == 14);

    // classification sanity: states
    static_assert(IsState<complex_domain, PoweredOff> && !IsEvent<complex_domain, PoweredOff>);
    static_assert(IsState<complex_domain, Starting> && !IsEvent<complex_domain, Starting>);
    static_assert(IsState<complex_domain, InitializingIO> && !IsEvent<complex_domain, InitializingIO>);
    static_assert(IsState<complex_domain, Running> && !IsEvent<complex_domain, Running>);
    static_assert(IsState<complex_domain, Paused> && !IsEvent<complex_domain, Paused>);
    static_assert(IsState<complex_domain, ErrorSoft> && !IsEvent<complex_domain, ErrorSoft>);
    static_assert(IsState<complex_domain, ErrorHard> && !IsEvent<complex_domain, ErrorHard>);
    static_assert(IsState<complex_domain, ShuttingDown> && !IsEvent<complex_domain, ShuttingDown>);
    static_assert(IsState<complex_domain, Maintenance> && !IsEvent<complex_domain, Maintenance>);
    static_assert(IsState<complex_domain, LockedOut> && !IsEvent<complex_domain, LockedOut>);

    // classification sanity: events
    static_assert(IsEvent<complex_domain, PowerOnEvt> && !IsState<complex_domain, PowerOnEvt>);
    static_assert(IsEvent<complex_domain, PowerOffEvt> && !IsState<complex_domain, PowerOffEvt>);
    static_assert(IsEvent<complex_domain, BootOkEvt> && !IsState<complex_domain, BootOkEvt>);
    static_assert(IsEvent<complex_domain, BootFailEvt> && !IsState<complex_domain, BootFailEvt>);
    static_assert(IsEvent<complex_domain, FatalErrorEvt> && !IsState<complex_domain, FatalErrorEvt>);
    static_assert(IsEvent<complex_domain, PauseEvt> && !IsState<complex_domain, PauseEvt>);
    static_assert(IsEvent<complex_domain, ResumeEvt> && !IsState<complex_domain, ResumeEvt>);
    static_assert(IsEvent<complex_domain, EnterMaintenanceEvt> && !IsState<complex_domain, EnterMaintenanceEvt>);
    static_assert(IsEvent<complex_domain, ExitMaintenanceEvt> && !IsState<complex_domain, ExitMaintenanceEvt>);
    static_assert(IsEvent<complex_domain, RecoverSoftEvt> && !IsState<complex_domain, RecoverSoftEvt>);
    static_assert(IsEvent<complex_domain, LockoutEvt> && !IsState<complex_domain, LockoutEvt>);
    static_assert(IsEvent<complex_domain, ResetEvt> && !IsState<complex_domain, ResetEvt>);
    static_assert(IsEvent<complex_domain, ShutdownCompleteEvt> && !IsState<complex_domain, ShutdownCompleteEvt>);
    static_assert(IsEvent<complex_domain, WatchdogTimeoutEvt> && !IsState<complex_domain, WatchdogTimeoutEvt>);

    // index existence for a few key states
    static_assert(complex_domain::template get_index<PoweredOff>() != meta::npos);
    static_assert(complex_domain::template get_index<Starting>() != meta::npos);
    static_assert(complex_domain::template get_index<Running>() != meta::npos);
    static_assert(complex_domain::template get_index<ErrorSoft>() != meta::npos);
    static_assert(complex_domain::template get_index<ErrorHard>() != meta::npos);
    static_assert(complex_domain::template get_index<LockedOut>() != meta::npos);

    // and for a few key events
    static_assert(complex_domain::template get_index<PowerOnEvt>() != meta::npos);
    static_assert(complex_domain::template get_index<PowerOffEvt>() != meta::npos);
    static_assert(complex_domain::template get_index<FatalErrorEvt>() != meta::npos);
    static_assert(complex_domain::template get_index<ShutdownCompleteEvt>() != meta::npos);
    static_assert(complex_domain::template get_index<WatchdogTimeoutEvt>() != meta::npos);

    // some pairwise uniqueness checks (no exact values assumed, just distinct)
    static_assert(complex_domain::template get_index<PoweredOff>() != complex_domain::template get_index<Running>());
    static_assert(complex_domain::template get_index<PoweredOff>() != complex_domain::template get_index<ErrorSoft>());
    static_assert(complex_domain::template get_index<Running>() != complex_domain::template get_index<ErrorSoft>());
    static_assert(complex_domain::template get_index<ErrorSoft>() != complex_domain::template get_index<ErrorHard>());
    static_assert(complex_domain::template get_index<ErrorHard>() != complex_domain::template get_index<LockedOut>());

    static_assert(complex_domain::template get_index<PowerOnEvt>() != complex_domain::template get_index<PowerOffEvt>());
    static_assert(complex_domain::template get_index<PowerOnEvt>() != complex_domain::template get_index<FatalErrorEvt>());
    static_assert(complex_domain::template get_index<PowerOffEvt>() != complex_domain::template get_index<FatalErrorEvt>());
    static_assert(complex_domain::template get_index<PauseEvt>() != complex_domain::template get_index<ResumeEvt>());
    static_assert(complex_domain::template get_index<ResetEvt>() != complex_domain::template get_index<LockoutEvt>());
    static_assert(complex_domain::template get_index<ShutdownCompleteEvt>() != complex_domain::template get_index<PowerOffEvt>());

    static_assert(complex_domain::state_index_roundtrip_ok);
    static_assert(complex_domain::event_index_roundtrip_ok);
}  // anonymous namespace
