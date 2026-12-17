#include "kernel/cmdline.hpp"

#include "kernel/libk/string.h" // NOLINT(misc-include-cleaner): include-cleaner attributes mem*/str* to the standard <string.h>

#include <stddef.h>

namespace cmdline {

bool find(const char* cmdline, const char* key, kstd::Span<const char>& value) {
    if (cmdline == nullptr) {
        return false;
    }

    const size_t key_length = strlen(key);
    bool found = false;
    const char* cursor = cmdline;
    while (*cursor != '\0') {
        while (*cursor == ' ') {
            ++cursor;
        }
        const char* token = cursor;
        while (*cursor != '\0' && *cursor != ' ') {
            ++cursor;
        }

        const auto token_length = static_cast<size_t>(cursor - token);
        if (token_length > key_length && token[key_length] == '=' && memcmp(token, key, key_length) == 0) {
            value = {token + key_length + 1, token_length - key_length - 1};
            found = true;
        }
    }
    return found;
}

} // namespace cmdline
