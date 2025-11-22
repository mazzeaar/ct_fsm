#include <fsm/fsm.hpp>
#include <print>

using namespace fsm;

namespace test1 {
    // states
    struct A {};
    struct B {};
    struct C {};

    // events
    struct X {};
    struct Y {};
    struct Z {};

    using t1 = Transition<A, B, X>;
    using t2 = Transition<B, C, Y>;
    using t3 = Transition<C, A, Z>;

    using domain        = Domain<t1, t2, t3>;
    using valid_machine = FSM<A, t1, t2, t3>;

    static_assert(not IsState<domain, X>);
    static_assert(IsEvent<domain, X>);

    // static_assert(IsAdjMatrix<typename valid_machine::adj>);
}  // namespace test1

template <typename... Ts> struct overloads : Ts... {
    using Ts::operator()...;
};

template <typename... Ts> overloads(Ts...) -> overloads<Ts...>;

int main() {
    using namespace test1;
    using namespace fsm;
    valid_machine machine{};

    using graph = typename valid_machine::graph;
    using cur   = typename valid_machine::cur_type;

    using event = typename valid_machine::domain::events_var;
    using state = typename valid_machine::domain::states_var;

    // auto next = get_next_states_variant<cur, graph>();
    //
    // for (const auto& n : next) {
    //     event e = std::get<0>(n);
    //     state s = std::get<1>(n);
    //
    //     auto event_visitor = overloads{[](const test1::X&) { std::print("x"); }, [](const test1::Y&) { std::print("y"); },
    //                                    [](const test1::Z&) { std::print("z"); }, [](auto) { std::print("invalid"); }};
    //
    //     auto state_visitor = overloads{[](const test1::A&) { std::print("a\n"); }, [](const test1::B&) { std::print("b\n"); },
    //                                    [](const test1::C&) { std::print("c\n"); }, [](auto) { std::print("invalid\n"); }};
    //
    //     std::visit(event_visitor, e);
    //     std::visit(state_visitor, s);
    // }

    valid_machine test_a{};
    std::print("a: {}\n", test_a.next_bitmap);
    FSM test_b = test_a.template next<X>();
    std::print("b: {}\n", test_b.next_bitmap);
    FSM test_c = test_b.template next<Y>();
    std::print("c: {}\n", test_c.next_bitmap);
    FSM test_d = test_c.template next<Z>();
    std::print("a: {}\n", test_d.next_bitmap);
    FSM test_e = test_d.template next<X>();
    std::print("b: {}\n", test_e.next_bitmap);
    FSM test_f = test_e.template next<Y>();
    std::print("c: {}\n", test_f.next_bitmap);
}
