#include "test/common/ktest.hpp"

#include "kernel/core.hpp"
#include "kernel/debug.hpp"

#include <stddef.h>

extern "C" {
    extern const ktest::TestCase __kernel_tests_start[];
    extern const ktest::TestCase __kernel_tests_end[];
}

namespace {

const ktest::TestCase* current_test = nullptr;
bool current_failed = false;

} // namespace

void ktest::report_failure(const char* file, int line, const char* expression) {
    console::println("    FAILED ", file, ":", console::Dec{line}, ": ", expression);
    current_failed = true;
}

void on_panic() {
    if (current_test != nullptr) {
        console::println("[ PANIC ] in ", current_test->suite, ".", current_test->name);
    }
    debug_exit(VIKING_DEBUG_EXIT_FAILURE);
}

extern "C" void kernel_main() {
    initialize_kernel();

    size_t total = 0;
    size_t failed = 0;
    for (const auto* test = __kernel_tests_start; test != __kernel_tests_end; ++test) {
        current_test = test;
        current_failed = false;
        console::println("[ RUN  ] ", test->suite, ".", test->name);
        test->function();
        console::println(current_failed ? "[ FAIL ] " : "[  OK  ] ", test->suite, ".", test->name);
        ++total;
        failed += current_failed ? 1 : 0;
    }
    current_test = nullptr;

    console::println(console::Dec{total}, " tests, ", console::Dec{failed}, " failed");
    debug_exit(total > 0 && failed == 0 ? VIKING_DEBUG_EXIT_SUCCESS : VIKING_DEBUG_EXIT_FAILURE);
}

KTEST(Sanity, sanity) {
    EXPECT(2 + 2 == 4);
}
