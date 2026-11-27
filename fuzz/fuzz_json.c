
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "../jsmn.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    // Create a null-terminated copy of the input
    char *json = malloc(size + 1);

    if (json == NULL) {
        return 0;
    }

    memcpy(json, data, size);
    json[size] = '\0';

    // Allocate memory for JSON tokens
    jsmntok_t *tokens = malloc((size + 1) * sizeof(jsmntok_t));

    if (tokens == NULL) {
        free(json);
        return 0;
    }

    // Initialize the parser
    jsmn_parser parser;
    jsmn_init(&parser);

    // Parse the input
    jsmn_parse(&parser, json, size, tokens, size + 1);

    // Release allocated memory
    free(tokens);
    free(json);

    return 0;
}
