#pragma once
#include "kernel/kstd/span.hpp"

namespace cmdline {

// Options are space-separated `key=value` tokens; when a key repeats, the last one wins.
[[nodiscard]] bool find(const char* cmdline, const char* key, kstd::Span<const char>& value);

} // namespace cmdline
