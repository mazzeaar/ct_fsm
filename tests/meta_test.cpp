#include <gtest/gtest.h>

#include <fsm/meta.hpp>
#include <tuple>
#include <type_traits>
#include <variant>

using namespace fsm::meta;

// -------------------------
// contains_type / ContainsType
// -------------------------

TEST(UtilityTest, ContainsTypeVoidSpecialization) {
    // Explicitly hit the contains_type<T, void> primary specialization
    EXPECT_FALSE((contains_type_v<int, void>) );
    EXPECT_FALSE((contains_type_v<double, void>) );
}

TEST(UtilityTest, ContainsTypeSingleElementTuple) {
    using Tup = std::tuple<int>;

    EXPECT_TRUE((contains_type_v<int, Tup>) );
    EXPECT_FALSE((contains_type_v<double, Tup>) );
}

TEST(UtilityTest, ContainsTypeMultiElementTuple) {
    using Tup = std::tuple<int, float, double, char>;

    EXPECT_TRUE((contains_type_v<int, Tup>) );
    EXPECT_TRUE((contains_type_v<float, Tup>) );
    EXPECT_TRUE((contains_type_v<double, Tup>) );
    EXPECT_TRUE((contains_type_v<char, Tup>) );

    EXPECT_FALSE((contains_type_v<long, Tup>) );
    EXPECT_FALSE((contains_type_v<unsigned, Tup>) );
}

TEST(UtilityTest, ContainsTypeConcept) {
    using Tup = std::tuple<int, float, double>;

    EXPECT_TRUE((ContainsType<int, Tup>) );
    EXPECT_TRUE((ContainsType<float, Tup>) );
    EXPECT_TRUE((!ContainsType<char, Tup>) );
    EXPECT_TRUE((!ContainsType<long double, Tup>) );
}

// -------------------------
// index_of
// -------------------------

TEST(UtilityTest, IndexOfSimpleTuple) {
    using Tup = std::tuple<int, double, char>;

    EXPECT_EQ((index_of_v<int, Tup>), 0U);
    EXPECT_EQ((index_of_v<double, Tup>), 1U);
    EXPECT_EQ((index_of_v<char, Tup>), 2U);
}

TEST(UtilityTest, IndexOfWithDuplicates) {
    using Tup = std::tuple<int, double, char, float>;

    // Should return index of first occurrence
    EXPECT_EQ((index_of_v<int, Tup>), 0U);
    EXPECT_EQ((index_of_v<double, Tup>), 1U);
    EXPECT_EQ((index_of_v<float, Tup>), 3U);
}

TEST(UtilityTest, IndexOfWithoutType) {
    using Tup = std::tuple<int, double, char, float>;

    EXPECT_NE((index_of_v<int, Tup>), fsm::meta::npos);
    EXPECT_NE((index_of_v<double, Tup>), fsm::meta::npos);
    EXPECT_NE((index_of_v<float, Tup>), fsm::meta::npos);

    EXPECT_EQ((index_of_v<bool, Tup>), fsm::meta::npos);
    EXPECT_EQ((index_of_v<long, Tup>), fsm::meta::npos);
}

// -------------------------
// is_disjoint / tuples_disjoint_v
// -------------------------

TEST(UtilityTest, DisjointEmptyTuples) {
    using A = std::tuple<>;
    using B = std::tuple<>;

    EXPECT_TRUE((tuples_disjoint_v<A, B>) );
}

TEST(UtilityTest, DisjointNonEmptyAndEmpty) {
    using A = std::tuple<int, double>;
    using B = std::tuple<>;

    EXPECT_TRUE((tuples_disjoint_v<A, B>) );
    EXPECT_TRUE((tuples_disjoint_v<B, A>) );
}

TEST(UtilityTest, DisjointNonOverlappingTuples) {
    using A = std::tuple<int, double>;
    using B = std::tuple<char, float>;

    EXPECT_TRUE((tuples_disjoint_v<A, B>) );
    EXPECT_TRUE((tuples_disjoint_v<B, A>) );
}

TEST(UtilityTest, NonDisjointOverlappingTuples) {
    using A = std::tuple<int, double>;
    using B = std::tuple<double, char>;

    EXPECT_FALSE((tuples_disjoint_v<A, B>) );
    EXPECT_FALSE((tuples_disjoint_v<B, A>) );
}

TEST(UtilityTest, NonDisjointWithDuplicates) {
    using A = std::tuple<int, int, float>;
    using B = std::tuple<double, int>;

    EXPECT_FALSE((tuples_disjoint_v<A, B>) );
    EXPECT_FALSE((tuples_disjoint_v<B, A>) );
}

// -------------------------
// tuple_to_variant
// -------------------------

TEST(UtilityTest, TupleToVariantBasic) {
    using Tup = std::tuple<int, double, char>;
    using Var = std::variant<int, double, char>;

    using Converted = tuple_to_variant_t<Tup>;

    EXPECT_TRUE((std::is_same_v<Var, Converted>) );
}

TEST(UtilityTest, TupleToVariantWithReferences) {
    using Tup = std::tuple<int&, const double&>;
    using Var = std::variant<int&, const double&>;

    using Converted = tuple_to_variant_t<Tup>;

    EXPECT_TRUE((std::is_same_v<Var, Converted>) );
}

// (No test for empty tuple -> variant<> because that would be ill-formed)

// -------------------------
// unique_types
// -------------------------

TEST(UtilityTest, UniqueTypesSingleElement) {
    using In  = std::tuple<int>;
    using Out = type_set_t<In>;

    EXPECT_TRUE((std::is_same_v<Out, std::tuple<int>>) );
}

TEST(UtilityTest, UniqueTypesAlreadyUnique) {
    using In  = std::tuple<int, double, char>;
    using Out = type_set_t<In>;

    // Order and contents should remain the same
    EXPECT_EQ((std::tuple_size_v<Out>), 3);
    EXPECT_TRUE((std::is_same_v<Out, std::tuple<int, double, char>>) );
}

TEST(UtilityTest, UniqueTypesWithDuplicates) {
    using In  = std::tuple<int, double, int, float, double, char, float>;
    using Out = type_set_t<In>;

    // First occurrences kept, later duplicates removed, same order
    using Expected = std::tuple<int, double, float, char>;

    EXPECT_EQ((std::tuple_size_v<Out>), (std::tuple_size_v<Expected>) );
    EXPECT_TRUE((std::is_same_v<Out, Expected>) );
}

TEST(UtilityTest, UniqueTypesAllDuplicates) {
    using In  = std::tuple<int, int, int, int>;
    using Out = type_set_t<In>;

    using Expected = std::tuple<int>;
    EXPECT_TRUE((std::is_same_v<Out, Expected>) );
}

// -------------------------
// concatenate
// -------------------------

TEST(UtilityTest, ConcatenateNonEmptyBothSides) {
    using A = std::tuple<int, float>;
    using B = std::tuple<double, char>;

    using Expected = std::tuple<int, float, double, char>;
    using Result   = concatenate_t<A, B>;

    EXPECT_TRUE((std::is_same_v<Expected, Result>) );
}

TEST(UtilityTest, ConcatenateWithItself) {
    using A = std::tuple<int, double>;

    using Expected = std::tuple<int, double, int, double>;
    using Result   = concatenate_t<A, A>;

    EXPECT_TRUE((std::is_same_v<Expected, Result>) );
}

TEST(UtilityTest, ConcatenateEmptyTuple) {
    using A = std::tuple<>;
    using B = std::tuple<>;

    using expected     = std::tuple<>;
    using concatenated = concatenate_t<A, B>;

    EXPECT_TRUE((std::is_same_v<expected, concatenated>) );
}

TEST(UtilityTest, ConcatenateHalfEmptyTuple) {
    using A = std::tuple<int, int, double>;
    using B = std::tuple<>;

    using expected     = A;
    using concatenated = concatenate_t<A, B>;

    EXPECT_TRUE((std::is_same_v<expected, concatenated>) );
}

TEST(UtilityTest, ConcatenateTuple) {
    using A = std::tuple<int, float, int>;
    using B = std::tuple<double, char, double>;

    using expected_A_B     = std::tuple<int, float, int, double, char, double>;
    using concatenated_A_B = concatenate_t<A, B>;

    EXPECT_TRUE((std::is_same_v<expected_A_B, concatenated_A_B>) );

    using expected_B_A     = std::tuple<double, char, double, int, float, int>;
    using concatenated_B_A = concatenate_t<B, A>;

    EXPECT_TRUE((std::is_same_v<expected_B_A, concatenated_B_A>) );
}
