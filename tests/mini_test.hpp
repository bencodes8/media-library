#pragma once
// mini_test — the smallest useful test harness. You'll replace this with a real
// framework (Catch2) in Project 5; until then, don't modify this file.
// Usage:  MINI_TEST(name) { CHECK(x == y); CHECK_THROWS(expr); }
//         int main() { return mini::run_all(); }
#include <exception>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

namespace mini {

struct Test { std::string name; std::function<void()> fn; };
inline std::vector<Test>& registry() { static std::vector<Test> r; return r; }
struct Registrar {
    Registrar(std::string n, std::function<void()> f) { registry().push_back({std::move(n), std::move(f)}); }
};

struct Failure : std::exception {
    std::string msg;
    explicit Failure(std::string m) : msg(std::move(m)) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

#define MINI_TEST(name) \
    static void mini_test_fn_##name(); \
    static ::mini::Registrar mini_reg_##name(#name, mini_test_fn_##name); \
    static void mini_test_fn_##name()

#define CHECK(expr) \
    do { if (!(expr)) throw ::mini::Failure(std::string("CHECK failed: ") + #expr + \
         "  [" + __FILE__ + ":" + std::to_string(__LINE__) + "]"); } while (0)

#define CHECK_THROWS(expr) \
    do { bool mini_threw_ = false; try { (void)(expr); } catch (...) { mini_threw_ = true; } \
         if (!mini_threw_) throw ::mini::Failure(std::string("CHECK_THROWS failed: ") + #expr + \
         " did not throw  [" + __FILE__ + ":" + std::to_string(__LINE__) + "]"); } while (0)

inline int run_all() {
    int failed = 0;
    for (const auto& t : registry()) {
        try { t.fn(); std::cout << "[PASS] " << t.name << '\n'; }
        catch (const std::exception& e) { ++failed; std::cout << "[FAIL] " << t.name << "\n       " << e.what() << '\n'; }
        catch (...) { ++failed; std::cout << "[FAIL] " << t.name << "  (non-std exception)\n"; }
    }
    std::cout << (registry().size() - failed) << '/' << registry().size() << " tests passed\n";
    return failed == 0 ? 0 : 1;
}

} // namespace mini
