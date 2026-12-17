#include "test/common/ktest.hpp"

#include "kernel/cmdline.hpp"
#include "kernel/kstd/span.hpp"

#include <stddef.h>

namespace {

template <size_t N>
bool equals(kstd::Span<const char> actual, const char (&expected)[N]) {
    if (actual.size() != N - 1) {
        return false;
    }
    for (size_t i = 0; i < N - 1; ++i) {
        if (actual[i] != expected[i]) {
            return false;
        }
    }
    return true;
}

} // namespace

KTEST(Cmdline, finds_only_option) {
    kstd::Span<const char> value;
    ASSERT(cmdline::find("loglevel=debug", "loglevel", value));
    EXPECT(equals(value, "debug"));
}

KTEST(Cmdline, finds_option_among_others) {
    kstd::Span<const char> value;
    ASSERT(cmdline::find("foo=1 loglevel=warn bar=2", "loglevel", value));
    EXPECT(equals(value, "warn"));
}

KTEST(Cmdline, ignores_extra_spaces) {
    kstd::Span<const char> value;
    ASSERT(cmdline::find("  foo=1   loglevel=info  ", "loglevel", value));
    EXPECT(equals(value, "info"));
}

KTEST(Cmdline, last_occurrence_wins) {
    kstd::Span<const char> value;
    ASSERT(cmdline::find("loglevel=debug loglevel=error", "loglevel", value));
    EXPECT(equals(value, "error"));
}

KTEST(Cmdline, empty_value_is_found) {
    kstd::Span<const char> value;
    ASSERT(cmdline::find("loglevel= foo=1", "loglevel", value));
    EXPECT(value.size() == 0);
}

KTEST(Cmdline, missing_option_is_not_found) {
    kstd::Span<const char> value;
    EXPECT(!cmdline::find("foo=1 bar=2", "loglevel", value));
    EXPECT(!cmdline::find("", "loglevel", value));
    EXPECT(!cmdline::find(nullptr, "loglevel", value));
}

KTEST(Cmdline, key_must_match_whole_token_name) {
    kstd::Span<const char> value;
    EXPECT(!cmdline::find("xloglevel=debug", "loglevel", value));
    EXPECT(!cmdline::find("loglevelx=debug", "loglevel", value));
    EXPECT(!cmdline::find("loglevel", "loglevel", value));
    EXPECT(!cmdline::find("log=debug", "loglevel", value));
}
