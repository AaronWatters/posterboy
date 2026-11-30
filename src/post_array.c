#include "array_post.h"

#include <curl/curl.h>
#include <stdio.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: post_array ENDPOINT_URL\n");
        return 1;
    }

    const char *endpoint = argv[1];
    const size_t shape[2] = {3, 4};
    float values[12];
    for (size_t i = 0; i < 12; ++i) {
        values[i] = (float)i;
    }

    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK) {
        fprintf(stderr, "Failed to initialize libcurl\n");
        return 1;
    }

    CURL *curl = curl_easy_init();
    if (curl == NULL) {
        fprintf(stderr, "Failed to create CURL easy handle\n");
        curl_global_cleanup();
        return 1;
    }

    long http_status = 0;
    CURLcode code = array_post(curl, endpoint, shape, 2, "float32", values, sizeof(values), &http_status);

    if (code != CURLE_OK) {
        fprintf(stderr, "libcurl error: %s\n", curl_easy_strerror(code));
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }

    printf("\nHTTP status: %ld\n", http_status);

    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 0;
}
