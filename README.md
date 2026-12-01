# posterboy

This repository provides C routines designed to send array data
from a compiled executable to an array visualization front end
implemented using 
<a href="https://github.com/AaronWatters/H5Gizmos">the H5Gizmos framework
(https://github.com/AaronWatters/H5Gizmos)</a>

The core implementation provides
C language functionality `array_post` to post raw arrays as bytes with libcurl.


## Prerequisites

- macOS or Linux
- C11 compiler (`cc`)
- `pkg-config`
- `libcurl`
- Python 3 (for `make test`)
- H5Gizmos installed in the Python environment to run the front end.

The repository includes:

- `src/`: The C language source implementation and example programs.
- `src/array_post.c`, `src/array_post.h`: The `array_post` implementation source.
- `src/post_array.c`: A very simple example program that sends one array and exits.
- `src/ants_array.c`: A less trivial example program that repeatedly sends arrays periodically.
- `zoom_postbox.py`: A python script implementing an array visualization front end. The script
implements a POST endpoint. The post endpoint accepts requests providing the array to visualize.
- `reference/`: Python implementations of the example programs for reference.

The `array_post` implementation requires a POST endpoint URL string which in this usage
is provided by the visualization front end.

## Build

```sh
make
```

## Install `H5Gizmos`

To run the front end script `zoom_postbox.py` install `H5Gizmos` in the python environment

```sh
python -m pip install h5gizmos
```

## Running the `post_array` example prograsm

The `post_array` program sends a single array once to the post end point.  It has the following usage:

```sh
./post_array ENDPOINT_URL
```

To use the `zoom_postbox.py` to recieve and visualize the array sent by `post_array`:

(1) Start the `zoom_postbox.py` front end:

```bash
$ python zoom_postbox.py 

Open gizmo using link (control-click / open link)

<a href="http://127.0.0.1:56604/gizmo/http/MGR_1796137802164_2/index.html" target="_blank">Click to open</a> <br> 
 GIZMO_LINK: http://127.0.0.1:56604/gizmo/http/MGR_1796137802164_2/index.html 
```

(2) Use a web browser to open the URL provided (which will be different than the above and in each run).
You will see a screen like this:

<img src="start_screen.png" width="500"/>

(3) <b>In another console window</b> use the PostBox endpoint provided to start the `post_array` program:

```bash
$ ./post_array http://127.0.0.1:56604/gizmo/http/MGR_1796137802164_2/postbox
OK
HTTP status: 200
$
```

The browser front end now displays the array sent by `post_array`:

<img src="small_array.png" width="500"/>

## Technical discussion

`post_array` sends 12 contiguous `float` values (`0` through `11`) to:

```text
ENDPOINT_URL?shape=3,4&dtype=float32
```

The request body is `sizeof(values)` bytes (48 bytes on supported macOS/Linux platforms) containing raw native `float` bytes in row-major `3x4` order.

The payload uses native byte order (matching the Python reference script). Receivers must interpret byte order accordingly.

The `zoom_postbox.py` front end supports grayscale arrays of shape `height,width`, color arrays of shape `height,width,3` for RGB colors, and
color arrays of shape `height,width,4` for RGBA color arrays with alpha channel.

## Ant simulation sender

The `ants_array` example program runs a simple "random walk" simulation and sends
the array representing the walks to the POST end point repeatedly.  It has the usage:

```bash
./ants_array POSTBOX_URL
```

`ants_array` simulates 1000 ants on a `1000x1000` toroidal grid, updates trail intensities, and posts the full float32 trail array every iteration using the same reusable `array_post(...)` helper.

To use the `zoom_postbox.py` to recieve and visualize the arrays sent by `ants_array` follow the sequence
as described for `post_array`:


(1) Start the `zoom_postbox.py` front end.

(2) Use a web browser to open the URL provided.

(3) <b>In another console window</b> use the PostBox endpoint provided to start the `ants_array` program:

```bash
$ ./ants_array http://127.0.0.1:56667/gizmo/http/MGR_1796138877495_2/postbox
```

The web browser visualization shows ants crawling across a surface leaving trails that fade:

<img src="ants.png" width="500"/>

The `zoom_postbox.py` front end supports zooming into the array visualization
and panning within the zoomed view.

Note that all of the URLs listed above will be different in different
runs of the `zoom_postbox.py` script.

## Reusable sender module

The
`src/array_post.c` and `src/array_post.h` source files provide a synchronous `array_post(...)` helper for reuse.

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

## Adding `array_post` to another build

1. Add `src/array_post.c` to your build and include `src/array_post.h` at the call site.
2. Compile `array_post.c` with libcurl headers (for example, `pkg-config --cflags libcurl`).
3. Link your final binary with libcurl (for example, `pkg-config --libs libcurl`).
4. In your runtime loop, initialize curl once, call `array_post(...)` for each payload, then clean up curl on exit.

The program that uses `array_post` must have some mechanism for
recieving the POST endpoint string to use in the function call --
via a command line argument or an environment variable or some other
mechanism.


## Test

```sh
make test
```

The integration test starts a local Python HTTP server on loopback and verifies method, query parameters, exact 48-byte payload, response body output, and printed HTTP status.
