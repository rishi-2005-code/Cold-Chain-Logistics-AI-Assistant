"""Conservative excursion metrics for irregular temperature observations."""
import math

def excursion_seconds(samples, low, high, max_gap):
    """Return (observed_outside_seconds, unknown_seconds), no interpolation."""
    if not all(map(math.isfinite, (low, high, max_gap))) or low > high or max_gap <= 0:
        raise ValueError("invalid limits")
    points = list(samples)
    if any(not math.isfinite(t) or not math.isfinite(v) for t, v in points):
        raise ValueError("non-finite reading")
    outside = unknown = 0.0
    for (t, v), (next_t, next_v) in zip(points, points[1:]):
        dt = next_t - t
        if dt <= 0:
            raise ValueError("timestamps must strictly increase")
        if dt > max_gap or ((low <= v <= high) != (low <= next_v <= high)):
            unknown += dt
        elif (v < low and next_v < low) or (v > high and next_v > high):
            outside += dt
        elif not low <= v <= high:
            unknown += dt
    return outside, unknown

if __name__ == "__main__":
    assert excursion_seconds([(0, 8), (60, 9), (120, 4)], 2, 6, 90) == (60, 60)
    assert excursion_seconds([(0, 4), (180, 4)], 2, 6, 90) == (0, 180)
    print("Synthetic checks passed; no shipment disposition implied.")
