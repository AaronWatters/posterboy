"""
Post an array to a postbox.

   $ python post_array.py ENDPOINT_URL

Post the byte contents of an array to the specified postbox endpoint.
To post an array, specify the shape and data type as query parameters 
in the URL.

   ENDPOINT_URL?shape=3,4&dtype=float32

with content being the raw bytes of the array.
"""

def post_array(array, to_endpoint_url):
    import numpy as np
    import requests

    shape = array.shape
    url_dtype = np.dtype(array.dtype).name
    url = f"{to_endpoint_url}?shape={','.join(map(str, shape))}&dtype={url_dtype}"
    return requests.post(url, data=array.tobytes())

def main():
    import sys
    if len(sys.argv) != 2:
        print("Usage: python post_array.py ENDPOINT_URL")
        return
    endpoint_url = sys.argv[1]

    import numpy as np

    array = np.arange(12, dtype=np.float32).reshape((3, 4))

    response = post_array(array, endpoint_url)
    print("Response:", response.status_code, response.text)

if __name__ == "__main__":
    main()
