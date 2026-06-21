// SPEC SUITE for Project 2. Done = all green. Do not edit tests to pass them.
#include "mini_test.hpp"

#include <memory>

#include "items.hpp"
#include "library.hpp"

using namespace media;

MINI_TEST(checkout_and_ontime_return_is_free) {
    Book b("Dune", "Frank Herbert", 412);
    MediaItem& m = b;                       // exercise via the base interface
    m.check_out(/*today=*/0, /*loan_days=*/14);
    CHECK(m.is_checked_out());
    CHECK(m.return_item(/*today=*/10) == 0);
    CHECK(!m.is_checked_out());
}

MINI_TEST(double_checkout_throws) {
    Book b("Dune", "FH", 412);
    b.check_out(0);
    CHECK_THROWS(b.check_out(1));
}

MINI_TEST(late_fee_uses_the_virtual_rate) {
    Book b("B", "a", 1);
    b.check_out(0, 14);                     // due day 14
    CHECK(b.return_item(20) == 6 * b.daily_late_fee_cents());  // 6 days late
}

MINI_TEST(film_rate_exceeds_book_rate) {
    Book b("B", "a", 1);
    Film f("F", "d", 100);
    CHECK(b.daily_late_fee_cents() > 0);
    CHECK(f.daily_late_fee_cents() > b.daily_late_fee_cents());
}

MINI_TEST(dispatch_through_base_pointer) {
    std::unique_ptr<MediaItem> m = std::make_unique<Film>("F", "d", 100);
    CHECK(m->type_name() == "Film");        // virtual dispatch, not Base's version
}

MINI_TEST(type_names_differ_per_type) {
    Book b("B", "a", 1);
    Audiobook ab("A", "n", 60);
    Film f("F", "d", 90);
    CHECK(b.type_name() != ab.type_name());
    CHECK(ab.type_name() != f.type_name());
}

MINI_TEST(empty_title_rejected) {
    CHECK_THROWS(Book("", "a", 1));
}

MINI_TEST(search_is_case_insensitive_across_types) {
    Library lib;
    lib.add(std::make_unique<Book>("Dune", "FH", 412));
    lib.add(std::make_unique<Film>("Dune: Part One", "DV", 155));
    lib.add(std::make_unique<Audiobook>("Project Hail Mary", "RP", 970));
    CHECK(lib.search("dune").size() == 2);
    CHECK(lib.search("DUNE").size() == 2);
    CHECK(lib.search("zzz").empty());
}

MINI_TEST(library_checkout_by_title) {
    Library lib;
    lib.add(std::make_unique<Book>("Dune", "FH", 412));
    lib.check_out("Dune", 0);
    CHECK_THROWS(lib.check_out("Dune", 1));   // already out
    CHECK_THROWS(lib.check_out("Nope", 0));   // unknown title
}

int main() { return mini::run_all(); }
