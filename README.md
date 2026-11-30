# posterboy

Post raw float32 arrays as bytes with libcurl.

## Prerequisites

- macOS or Linux
- C11 compiler (`cc`)
- `pkg-config`
- `libcurl`
- Python 3 (for `make test`)

## Build

```sh
make
```

## Run

```sh
./post_array ENDPOINT_URL
```

`post_array` sends 12 contiguous `float` values (`0` through `11`) to:

```text
ENDPOINT_URL?shape=3,4&dtype=float32
```

The request body is `sizeof(values)` bytes (48 bytes on supported macOS/Linux platforms) containing raw native `float` bytes in row-major `3x4` order.

The payload uses native byte order (matching the Python reference script). Receivers must interpret byte order accordingly.

## Ant simulation sender

Build and run the C port of `ants_array.py`:

```sh
./ants_array POSTBOX_URL
```

`ants_array` simulates 1000 ants on a `1000x1000` toroidal grid, updates trail intensities, and posts the full float32 trail array every iteration using the same reusable `array_post(...)` helper.

## Reusable sender module

`src/array_post.c` and `src/array_post.h` provide a synchronous `array_post(...)` helper for reuse.

Intended periodic loop structure:

```text
curl_global_init(...)
curl = curl_easy_init()
while running:
    update_array_data()
    array_post(curl, endpoint, shape, ndim, dtype, data, byte_count, &http_status)
curl_easy_cleanup(curl)
curl_global_cleanup()
```

## Test

```sh
make test
```

The integration test starts a local Python HTTP server on loopback and verifies method, query parameters, exact 48-byte payload, response body output, and printed HTTP status.
