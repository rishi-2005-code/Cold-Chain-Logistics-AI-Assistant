# Excursion metric interpretation

The standalone helper `scripts/excursion_metrics.py` accepts timestamp/temperature pairs in increasing order. Use seconds for timestamps and consistent temperature units for both readings and limits.

```python
from scripts.excursion_metrics import excursion_seconds
outside, unknown = excursion_seconds([(0,8),(60,9),(120,4)],2,6,90)
# Expected: 60 seconds classified outside, 60 seconds unknown.
```

An interval with two out-of-range endpoints on the same side is classified outside for this discrete metric; that does not prove the temperature stayed outside throughout the interval. A threshold crossing or oversized gap remains unknown. The helper does not extrapolate before the first or after the last sample. Document the sampling cadence and gap threshold with every report.

Run `python scripts/test_excursion_metrics.py` for synthetic edge cases. Product disposition requires the approved product-specific SOP and actual sensor evidence; this metric alone cannot determine safety.
