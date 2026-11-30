
"""
This script exercises posting a NumPy array to a postbox endpoint.

It models ants moving on a grid representing a toroial surface.
That is when a point moves off the edge of the grid, it wraps around to the opposite side.

NUM_ANTS ants move on the grid leaving trails that fade over time.

At each step each ant moves to a neighboring cell, depositing trail intensity.

Then each cell is updated to reflect the fading of the trail intensity over time.

usage:
    python ants_array.py <postbox_url>
"""

NUM_ANTS = 1000

GRID_SIZE = 1000

MAX_TRAIL_INTENSITY = 100.0

from post_array import post_array

class Runner:

    def __init__(self, num_ants=NUM_ANTS, grid_size=GRID_SIZE, max_trail_intensity=MAX_TRAIL_INTENSITY):
        import numpy as np
        self.num_ants = num_ants
        self.grid_size = grid_size
        self.max_trail_intensity = max_trail_intensity
        self.trail = np.zeros((grid_size, grid_size), dtype=np.float32)
        self.ants = np.random.randint(0, grid_size, size=(num_ants, 2))

    def step(self):
        import numpy as np
        # Move each ant to a neighboring cell
        moves = np.random.randint(-1, 2, size=(self.num_ants, 2))
        self.ants = (self.ants + moves) % self.grid_size
        # Deposit trail intensity
        for ant in self.ants:
            self.trail[ant[0], ant[1]] = self.max_trail_intensity
        # Fade trail intensity
        self.trail *= 0.99

    def post_array(self, postbox_url, array):
        post_array(array, postbox_url)

    def run(self, postbox_url, inner_loop=10, limit=10000):
        import time
        for iteration in range(limit):
            for _ in range(inner_loop):
                self.step()
            self.post_array(postbox_url, self.trail)
            print(f"Iteration {iteration} posted.")
            time.sleep(0.1)

if __name__ == "__main__":
    import sys
    if len(sys.argv) != 2:
        print("usage: python ants_array.py <postbox_url>")
        sys.exit(1)
    postbox_url = sys.argv[1]
    runner = Runner()
    runner.run(postbox_url)
