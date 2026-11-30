#define _POSIX_C_SOURCE 200809L

#include "array_post.h"

#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ANTS 1000
#define GRID_SIZE 1000
#define MAX_TRAIL_INTENSITY 100.0f
#define TRAIL_FADE_FACTOR 0.99f
#define DEFAULT_INNER_LOOP 10
#define DEFAULT_LIMIT 10000

typedef struct {
    size_t num_ants;
    size_t grid_size;
    float max_trail_intensity;
    float *trail;
    size_t *ants;
} Runner;

static int runner_init(Runner *runner, size_t num_ants, size_t grid_size, float max_trail_intensity) {
    if (runner == NULL || num_ants == 0 || grid_size == 0) {
        return 0;
    }

    runner->num_ants = num_ants;
    runner->grid_size = grid_size;
    runner->max_trail_intensity = max_trail_intensity;
    runner->trail = calloc(grid_size * grid_size, sizeof(float));
    runner->ants = malloc(num_ants * 2 * sizeof(size_t));
    if (runner->trail == NULL || runner->ants == NULL) {
        free(runner->trail);
        free(runner->ants);
        runner->trail = NULL;
        runner->ants = NULL;
        return 0;
    }

    for (size_t i = 0; i < num_ants; ++i) {
        runner->ants[i * 2] = (size_t)(rand() % (int)grid_size);
        runner->ants[i * 2 + 1] = (size_t)(rand() % (int)grid_size);
    }
    return 1;
}

static void runner_destroy(Runner *runner) {
    if (runner == NULL) {
        return;
    }
    free(runner->trail);
    free(runner->ants);
    runner->trail = NULL;
    runner->ants = NULL;
}

static size_t wrapped_move(size_t position, size_t grid_size) {
    int delta = (rand() % 3) - 1;
    int updated = (int)position + delta;
    if (updated < 0) {
        updated += (int)grid_size;
    } else if ((size_t)updated >= grid_size) {
        updated -= (int)grid_size;
    }
    return (size_t)updated;
}

static void runner_step(Runner *runner) {
    size_t grid_size = runner->grid_size;

    for (size_t i = 0; i < runner->num_ants; ++i) {
        size_t x = wrapped_move(runner->ants[i * 2], grid_size);
        size_t y = wrapped_move(runner->ants[i * 2 + 1], grid_size);
        runner->ants[i * 2] = x;
        runner->ants[i * 2 + 1] = y;
        runner->trail[x * grid_size + y] = runner->max_trail_intensity;
    }

    size_t cell_count = grid_size * grid_size;
    for (size_t i = 0; i < cell_count; ++i) {
        runner->trail[i] *= TRAIL_FADE_FACTOR;
    }
}

static int sleep_100ms(void) {
    struct timespec duration;
    duration.tv_sec = 0;
    duration.tv_nsec = 100000000L;
    return nanosleep(&duration, NULL) == 0;
}

static int runner_run(Runner *runner, CURL *curl, const char *endpoint, size_t inner_loop, size_t limit) {
    const size_t shape[2] = {runner->grid_size, runner->grid_size};
    size_t bytes = runner->grid_size * runner->grid_size * sizeof(float);

    for (size_t iteration = 0; iteration < limit; ++iteration) {
        for (size_t i = 0; i < inner_loop; ++i) {
            runner_step(runner);
        }

        long http_status = 0;
        CURLcode code = array_post(curl, endpoint, shape, 2, "float32", runner->trail, bytes, &http_status);
        if (code != CURLE_OK) {
            fprintf(stderr, "libcurl error: %s\n", curl_easy_strerror(code));
            return 0;
        }
        printf("Iteration %zu posted.\n", iteration);
        if (!sleep_100ms()) {
            fprintf(stderr, "sleep interrupted\n");
            return 0;
        }
    }

    return 1;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("usage: ants_array <postbox_url>\n");
        return 1;
    }

    srand((unsigned int)time(NULL));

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

    Runner runner = {0};
    if (!runner_init(&runner, NUM_ANTS, GRID_SIZE, MAX_TRAIL_INTENSITY)) {
        fprintf(stderr, "Failed to initialize runner state\n");
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }

    int ok = runner_run(&runner, curl, argv[1], DEFAULT_INNER_LOOP, DEFAULT_LIMIT);
    runner_destroy(&runner);
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return ok ? 0 : 1;
}
