#include <iostream>
#include <memory>

#include "items.hpp"
#include "library.hpp"

int main() {
    Library lib;
    lib.add(std::make_unique<Book>("Dune", "Frank Herbert", 412));
    lib.add(std::make_unique<Audiobook>("Dune", "Scott Brick", 1260));
    lib.add(std::make_unique<Film>("Dune: Part One", "Denis Villeneuve", 155));

    lib.check_out("Dune", /*today=*/0);
    const auto fee = lib.return_item("Dune", /*today=*/20);
    std::cout << "fee: " << fee << " cents\n";

    for (const MediaItem* hit : lib.search("dune"))
        std::cout << *hit << '\n';

    lib.print_catalog(std::cout);
    std::cout << "scaffold builds — start implementing!\n";
    return 0;
}
