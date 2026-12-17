#pragma once

namespace ktest {

struct TestCase {
    const char* suite;
    const char* name;
    void (*function)();
};

void report_failure(const char* file, int line, const char* expression);

} // namespace ktest

// NOLINTBEGIN(cppcoreguidelines-macro-usage,misc-use-anonymous-namespace)
#define KTEST(suite, name)                                                            \
    static void ktest_##suite##_##name();                                             \
    [[gnu::used, gnu::section(".kernel_tests")]]                                      \
    static constexpr ktest::TestCase ktest_case_##suite##_##name{                     \
        #suite, #name, &ktest_##suite##_##name};                                      \
    static void ktest_##suite##_##name()

#define EXPECT(expr)                                                                  \
    do { if (!(expr)) ktest::report_failure(__FILE__, __LINE__, #expr); } while (0)

#define ASSERT(expr)                                                                  \
    do { if (!(expr)) { ktest::report_failure(__FILE__, __LINE__, #expr); return; } } while (0)
// NOLINTEND(cppcoreguidelines-macro-usage,misc-use-anonymous-namespace)
