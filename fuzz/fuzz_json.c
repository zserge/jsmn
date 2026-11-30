
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "../jsmn.h"

#ifdef __cplusplus
extern "C" {
#endif

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    // Create a null-terminated copy of the input
    char *json = (char *)malloc(size + 1);

    if (json == NULL) {
        return 0;
    }

    memcpy(json, data, size);
    json[size] = '\0';

    // Allocate memory for JSON tokens
    jsmntok_t *tokens = (jsmntok_t *)malloc((size + 1) * sizeof(jsmntok_t));

    if (tokens == NULL) {
        free(json);
        return 0;
    }

    // First test: parse with sufficient token space
    jsmn_parser parser;
    jsmn_init(&parser);

    jsmn_parse(&parser, json, size, tokens, size + 1);

    // Second test: parse with limited token space
    jsmn_init(&parser);

    unsigned int limited_capacity = 0;

    if (size > 0) {
        limited_capacity = (unsigned int)(data[0] % (size + 1));
    }

    jsmn_parse(&parser, json, size, tokens, limited_capacity);

    // Third test: parse without storing tokens
    jsmn_init(&parser);

    jsmn_parse(&parser, json, size, NULL, 0);

    // Release allocated memory
    free(tokens);
    free(json);

    return 0;
}

#ifdef __cplusplus
}
#endif
