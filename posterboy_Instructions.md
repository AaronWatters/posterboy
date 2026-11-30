# Instructions for the GitHub coding agent

Create a small **C11 repository** that ports the reference Python script below to C using **libcurl**. Build one executable now, `post_array`, and put the HTTP posting code in a reusable module so future executables can send arrays periodically.

## Implement `post_array ENDPOINT_URL`

- Accept one argument. Print a usage message if it’s missing or if extra arguments are supplied.
- Create a contiguous array of 12 `float` values, `0` through `11`, representing a row-major `3 × 4` array.
- POST the raw array bytes to `ENDPOINT_URL?shape=3,4&dtype=float32`. Use `sizeof values` for the body length. The body should be 48 bytes on the supported macOS and Linux platforms.
- Match the Python script’s request body and query parameters. Suppress libcurl’s default form `Content-Type` header, since the Python script sends raw bytes without setting that header.
- Print the response body and HTTP status. Let libcurl stream the response to stdout and print the status afterward. Report transport failures to stderr and return a nonzero exit code.

## Make the sender reusable

Use `src/post_array.c` for the command-line program and `src/array_post.c` plus `src/array_post.h` for the shared posting code. Keep argument parsing, example array generation, and CLI output decisions in the executable.

Use a synchronous function with this signature or an equivalent one.

```c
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
```

The caller owns the libcurl easy handle and can reuse it for successive posts. Each call supplies its own shape, dtype, buffer, and byte count. Use `CURLOPT_POSTFIELDSIZE_LARGE` to send the explicit byte count. The caller’s buffer must stay valid until the call returns. Keep the HTTP status separate from the transport result so future programs can decide how to handle server errors and network errors.

Document the intended loop in a few lines of pseudocode. Initialize libcurl and an easy handle once, update the array and call `array_post()` each iteration, then clean up when the loop exits. Leave timing and retry decisions to those future programs.

## Build and verify

- Add a small `Makefile` that gets libcurl flags from `pkg-config`. Support `make`, `make test`, and `make clean`.
- Add a local integration test using Python’s standard-library HTTP server. Run the executable against it and verify the POST method, the `shape` and `dtype` query parameters, and the exact 48-byte body for values `0` through `11`. Return a known status and body and verify that the executable reports both. Use loopback so the test needs no external endpoint or credentials.
- Add a short README with the macOS and Linux prerequisites, build and run commands, and the wire format. State that the payload uses native byte order, matching the Python script, and that the receiver must interpret it accordingly.

Run `make` and `make test` before completing the task.

## Reference implementation in `post_array.py`

```python
"""
Post an array to a postbox.

   $ python post_array.py ENDPOINT_URL

Post the byte contents of an array to the specified postbox endpoint.
To post an array, specify the shape and data type as query parameters 
in the URL.

   ENDPOINT_URL?shape=3,4&dtype=float32

with content being the raw bytes of the array.
"""

def main():
    import sys
    if len(sys.argv) != 2:
        print("Usage: python post_array.py ENDPOINT_URL")
        return
    endpoint_url = sys.argv[1]

    import numpy as np
    import requests

    shape = (3, 4)
    # get the dtype name safely
    dtype = np.float32
    url_dtype = np.dtype(dtype).name
    array = np.arange(np.prod(shape), dtype=dtype).reshape(shape)

    url = f"{endpoint_url}?shape={','.join(map(str, shape))}&dtype={url_dtype}"
    response = requests.post(url, data=array.tobytes())
    print("Response:", response.status_code, response.text)

if __name__ == "__main__":
    main()
```
