#ifndef ARRAY_POST_H
#define ARRAY_POST_H

#include <curl/curl.h>
#include <stddef.h>

CURLcode array_post(
    CURL *curl,
    const char *endpoint,
    const size_t *shape,
    size_t ndim,
    const char *dtype,
    const void *data,
    size_t byte_count,
    long *http_status
);

#endif
