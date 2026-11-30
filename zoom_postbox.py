
from H5Gizmos.python.gz_zoomer import Zoomer
from H5Gizmos.python import gz_PostBox
import H5Gizmos as gz
import numpy as np

start_array = np.zeros((3, 3))

zoomer = Zoomer(start_array, width=500, height=500)
text = gz.Text("Zoomed Array")
stack = gz.Stack([text, zoomer])

def load_array(array, query_parameters):
    print("Loaded array:", array.shape)
    print("Query parameters:", query_parameters)
    zoomer.update_img(array)

def setup_postbox():
    zoomer.serve_postbox("postbox", load_array, gz_PostBox.ArrayPostBox)
    url = zoomer.postbox_url("postbox")
    print("postbox url:", url)
    text.text("Postbox URL: " + url)

zoomer.call_when_started(setup_postbox)

gz.serve(stack.link())
