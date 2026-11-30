#include "array_post.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int append_shape(char *dest, size_t dest_size, const size_t *shape, size_t ndim) {
    size_t used = 0;
    for (size_t i = 0; i < ndim; ++i) {
        int written = snprintf(dest + used, dest_size - used, "%s%zu", (i == 0) ? "" : ",", shape[i]);
        if (written < 0 || (size_t)written >= dest_size - used) {
            return 0;
        }
        used += (size_t)written;
    }
    return 1;
}

CURLcode array_post(
    CURL *curl,
    const char *endpoint,
    const size_t *shape,
    size_t ndim,
    const char *dtype,
    const void *data,
    size_t byte_count,
    long *http_status
) {
    if (http_status != NULL) {
        *http_status = 0;
    }
    if (curl == NULL || endpoint == NULL || shape == NULL || ndim == 0 || dtype == NULL || data == NULL) {
        return CURLE_BAD_FUNCTION_ARGUMENT;
    }

    char shape_buf[128];
    if (!append_shape(shape_buf, sizeof(shape_buf), shape, ndim)) {
        return CURLE_OUT_OF_MEMORY;
    }

    size_t endpoint_len = strlen(endpoint);
    size_t dtype_len = strlen(dtype);
    size_t url_len = endpoint_len + 1 + strlen("shape=") + strlen(shape_buf) + strlen("&dtype=") + dtype_len + 1;
    char *url = malloc(url_len);
    if (url == NULL) {
        return CURLE_OUT_OF_MEMORY;
    }

    const char separator = strchr(endpoint, '?') == NULL ? '?' : '&';
    snprintf(url, url_len, "%s%cshape=%s&dtype=%s", endpoint, separator, shape_buf, dtype);

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, "Content-Type:");
    if (headers == NULL) {
        free(url);
        return CURLE_OUT_OF_MEMORY;
    }

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE_LARGE, (curl_off_t)byte_count);

    CURLcode code = curl_easy_perform(curl);
    if (code == CURLE_OK && http_status != NULL) {
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, http_status);
    }

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, NULL);
    curl_slist_free_all(headers);
    free(url);
    return code;
}
