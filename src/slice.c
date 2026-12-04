#include <myclibs/safety.h>
#include <myclibs/slice.h>

#include <ctype.h>
#include <stdint.h>
#include <string.h>

slice_t new_slice(size_t len, const uint8_t ptr[static len]) {
    return (slice_t){len, ptr};
}

slice_t slice_from_cstr(const char ptr[static 1]) {
    myclibs_check(ptr, "String must not be null");
    return new_slice(strlen(ptr), (const uint8_t *)ptr);
}

slice_t slice_arenadup(struct arena_s *arena, slice_t src) {
    if (!src.len) {
        return SLICE_EMPTY;
    }
    return new_slice(src.len, arena_memdup(arena, src.ptr, src.len));
}

size_t slice_len(slice_t s) { return s.len; }

uint8_t slice_at(slice_t s, size_t index) {
    myclibs_check(index < s.len, "Index out of bounds index %zu length %zu",
                  index, s.len);
    return s.ptr[index];
}

uint8_t slice_front(slice_t s) {
    myclibs_check(s.len, "Index out of bounds index 0 length %zu", s.len);

    return s.ptr[0];
}

uint8_t slice_back(slice_t s) {
    myclibs_check(s.len, "Index out of bounds index 0 length %zu", s.len);

    return s.ptr[s.len - 1];
}

bool slice_is_empty(slice_t s) { return s.len == 0; }

slice_t slice_trim_left(slice_t sv) {
    size_t so = 0;
    while (so < sv.len && isspace(sv.ptr[so])) {
        so++;
    }

    if (so == 0) {
        return sv;
    }
    return new_slice(sv.len - so, sv.ptr + so);
}

slice_t slice_trim_right(slice_t sv) {
    size_t eo = sv.len;
    while (eo > 0 && isspace(sv.ptr[eo - 1])) {
        eo--;
    }

    if (eo == sv.len) {
        return sv;
    }
    return new_slice(eo, sv.ptr);
}

slice_t slice_trim(slice_t sv) {
    size_t so = 0;
    size_t eo = sv.len;

    while (so < eo && isspace(sv.ptr[so])) {
        so++;
    }
    while (eo > so && isspace(sv.ptr[eo - 1])) {
        eo--;
    }

    if (so >= eo) {
        return SLICE_EMPTY;
    }
    return new_slice(eo - so, sv.ptr + so);
}

slice_t slice_remove_prefix(slice_t sv, size_t n) {
    myclibs_check(n <= sv.len,
                  "Index out of bounds: substring %zu vs string %zu", n,
                  sv.len);

    if (!n) {
        return sv;
    }
    return new_slice(sv.len - n, sv.ptr + n);
}

slice_t slice_remove_suffix(slice_t sv, size_t n) {
    myclibs_check(n <= sv.len,
                  "Index out of bounds: substring %zu vs string %zu", n,
                  sv.len);

    return new_slice(sv.len - n, sv.ptr);
}

slice_t slice_substr(slice_t sv, size_t start, size_t end) {
    myclibs_check(start <= sv.len, "Index out of bounds: %zu length %zu", start,
                  sv.len);
    myclibs_check(end <= sv.len, "Index out of bounds: %zu length %zu", end,
                  sv.len);
    myclibs_check(end >= start, "Index out of bounds: start %zu, end %zu",
                  start, end);

    if (start == end) {
        return SLICE_EMPTY;
    }
    return new_slice(end - start, sv.ptr + start);
}

bool slice_equal(slice_t sv1, slice_t sv2) {
    if (sv1.len != sv2.len) {
        return false;
    }

    if (!sv1.len) {
        return true;
    }

    return memcmp(sv1.ptr, sv2.ptr, sv1.len) == 0;
}

const char *slice_to_cstr(struct arena_s *arena, slice_t slice) {
    char *data = arena_alloc(arena, slice.len + 1);
    if (slice.len) {
        memcpy(data, slice.ptr, slice.len);
    }
    data[slice.len] = '\0';
    return data;
}

int64_t slice_to_integer(slice_t slice) {
    myclibs_check(slice.len, "Slice is empty");

    size_t i = 0;
    bool negative = false;

    if (slice.ptr[i] == '-' || slice.ptr[i] == '+') {
        negative = slice.ptr[i] == '-';
        i++;
    }

    size_t digits_start = i;
    int64_t value = 0;

    for (; i < slice.len; i++) {
        uint8_t c = slice.ptr[i];
        if (c < '0' || c > '9') {
            break;
        }
        int64_t digit = c - '0';
        myclibs_check(value <= (INT64_MAX - digit) / 10,
                      "Integer overflow in slice");
        value = value * 10 + digit;
    }

    myclibs_check(i > digits_start, "Slice has no digits");

    return negative ? -value : value;
}

bool slice_starts_with(slice_t target, slice_t prefix) {
    if (prefix.len > target.len) {
        return false;
    }

    if (!prefix.len) {
        return true;
    }

    return memcmp(target.ptr, prefix.ptr, prefix.len) == 0;
}
