#include <doctest/doctest.h>  // for ResultBuilder, CHECK, Expr...

#include <mywheel/dllist.hpp>  // for Dllist, DllIterator, oper...
#include <utility>             // for pair

using namespace std;

TEST_CASE("Test dllist") {
    auto L1 = Dllist<std::pair<int, int>>{std::make_pair(0, 0)};
    auto L2 = Dllist<std::pair<int, int>>{std::make_pair(0, 0)};
    auto d = Dllink<std::pair<int, int>>{std::make_pair(0, 0)};
    auto e = Dllink<std::pair<int, int>>{std::make_pair(0, 0)};
    auto f = Dllink<std::pair<int, int>>{std::make_pair(0, 0)};
    CHECK(L1.is_empty());

    L1.appendleft(e);
    CHECK_FALSE(L1.is_empty());

    L1.appendleft(f);
    L1.append(d);
    L2.append(L1.pop());
    L2.append(L1.popleft());
    CHECK_FALSE(L1.is_empty());
    CHECK_FALSE(L2.is_empty());

    auto count = 0U;
    for (const auto& _ : L2) {
        [[maybe_unused]] const auto& dummy = _;
        count += 1;
    }
    CHECK_EQ(count, 2);
}

TEST_CASE("Test dllist pop") {
    auto L1 = Dllist<std::pair<int, int>>{std::make_pair(0, 0)};
    auto d = Dllink<std::pair<int, int>>{std::make_pair(1, 1)};
    auto e = Dllink<std::pair<int, int>>{std::make_pair(2, 2)};
    auto f = Dllink<std::pair<int, int>>{std::make_pair(3, 3)};

    L1.append(d);
    L1.append(e);
    L1.append(f);

    auto count = 0;
    for (const auto& _ : L1) {
        [[maybe_unused]] const auto& dummy = _;
        count++;
    }
    CHECK_EQ(count, 3);

    auto& popped = L1.pop();
    CHECK_EQ(popped.data.first, 3);

    count = 0;
    for (const auto& _ : L1) {
        [[maybe_unused]] const auto& dummy = _;
        count++;
    }
    CHECK_EQ(count, 2);

    auto& popped_left = L1.popleft();
    CHECK_EQ(popped_left.data.first, 1);

    count = 0;
    for (const auto& _ : L1) {
        [[maybe_unused]] const auto& dummy = _;
        count++;
    }
    CHECK_EQ(count, 1);

    L1.pop();
    CHECK(L1.is_empty());
}

TEST_CASE("Move non-empty dllist preserves boundaries and empties source") {
    Dllink<int> first{1}, second{2}, added{3};
    Dllist<int> source{0};
    source.append(first);
    source.append(second);
    Dllist<int> destination{std::move(source)};
    REQUIRE(source.is_empty());
    CHECK_EQ(&destination.popleft(), &first);
    CHECK_EQ(&destination.pop(), &second);
    CHECK(destination.is_empty());
    source.append(added);
    CHECK_EQ(&source.pop(), &added);
    CHECK(source.is_empty());
}

TEST_CASE("Move singleton dllist preserves both sentinel links") {
    Dllink<int> only{1};
    Dllist<int> source{0};
    source.append(only);
    Dllist<int> destination{std::move(source)};
    REQUIRE(source.is_empty());
    CHECK_EQ(&destination.popleft(), &only);
    CHECK(destination.is_empty());
}

TEST_CASE("Move empty dllist leaves two valid empty lists") {
    Dllink<int> first{1}, second{2};
    Dllist<int> source{0};
    Dllist<int> destination{std::move(source)};
    REQUIRE(source.is_empty());
    REQUIRE(destination.is_empty());
    source.append(first);
    destination.append(second);
    CHECK_EQ(&source.pop(), &first);
    CHECK_EQ(&destination.pop(), &second);
    CHECK(source.is_empty());
    CHECK(destination.is_empty());
}

TEST_CASE("Moved dllist survives destruction of its original sentinel") {
    Dllink<int> first{1}, second{2};
    auto destination = [&] {
        Dllist<int> source{0};
        source.append(first);
        source.append(second);
        return Dllist<int>{std::move(source)};
    }();

    auto it = destination.begin();
    REQUIRE(it != destination.end());
    CHECK_EQ((*it).data, 1);
    ++it;
    REQUIRE(it != destination.end());
    CHECK_EQ((*it).data, 2);
    ++it;
    CHECK(it == destination.end());
    CHECK_EQ(&destination.pop(), &second);
    CHECK_EQ(&destination.popleft(), &first);
    CHECK(destination.is_empty());
}
