#include <myclibs/arena.h>
#include <myclibs/dynarr.h>
#include <myclibs/slice.h>

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

int main(void) {
    struct arena_s arena = {0};
    dynarr_t(slice_t) words = nullptr;
    dynarr_init(&words, &arena);

    char *line = nullptr;
    size_t capacity = 0;
    ssize_t length;

    while ((length = getline(&line, &capacity, stdin)) != -1) {
        slice_t text = new_slice((size_t)length, (const uint8_t *)line);
        size_t i = 0;

        while (i < text.len) {
            while (i < text.len && isspace(text.ptr[i])) {
                i++;
            }

            size_t start = i;
            while (i < text.len && !isspace(text.ptr[i])) {
                i++;
            }

            if (i > start) {
                slice_t word = slice_substr(text, start, i);
                dynarr_append(&words, &arena, slice_arenadup(&arena, word));
            }
        }
    }

    free(line);

    printf("%zu words\n", dynarr_len(words));
    for (size_t i = 0; i < dynarr_len(words) && i < 5; i++) {
        printf(SLICE_FMT "\n", SLICE_ARG(words[i]));
    }

    arena_free(&arena);
    return 0;
}
