#pragma once

#include <myclibs/arena.h>

#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct slice_s {
    size_t len;
    const uint8_t *ptr;
};

typedef struct slice_s slice_t;

#define SLICE_FMT "%.*s"
#define SLICE_ARG(slice)                                                       \
    (int)((slice).len > INT_MAX ? INT_MAX : (slice).len), ((slice_t)(slice)).ptr
#define SLICE_EMPTY ((slice_t){.ptr = (const uint8_t *)"", .len = 0})

slice_t new_slice(size_t len, const uint8_t ptr[static len]);

#define slice_from_literal(literal)                                            \
    (slice_t){.ptr = (const uint8_t *)("" literal ""),                         \
              .len = sizeof(literal) - 1}

slice_t slice_from_cstr(const char ptr[static 1]);

slice_t slice_arenadup(struct arena_s *arena, slice_t src);

size_t slice_len(slice_t s);

uint8_t slice_at(slice_t s, size_t index);

uint8_t slice_front(slice_t s);

uint8_t slice_back(slice_t s);

bool slice_is_empty(slice_t s);

slice_t slice_trim_left(slice_t sv);

slice_t slice_trim_right(slice_t sv);

slice_t slice_trim(slice_t sv);

slice_t slice_remove_prefix(slice_t sv, size_t n);

slice_t slice_remove_suffix(slice_t sv, size_t n);

slice_t slice_substr(slice_t sv, size_t start, size_t end);

bool slice_equal(slice_t sv1, slice_t sv2);

const char *slice_to_cstr(struct arena_s *arena, slice_t slice);

int64_t slice_to_integer(slice_t slice);

bool slice_starts_with(slice_t target, slice_t prefix);
