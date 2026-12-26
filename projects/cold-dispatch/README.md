# Cold Dispatch

Which depot should supply each store when cheaper routes can leave another store stranded? This C++17 planner maximizes on-time refrigerated crate deliveries, then minimizes the transport cost for that volume. It runs independently of the assistant, database and model providers.

## Try the counterexample

From this folder, with Make and a C++17 compiler:

```sh
make demo
make test
```

The [example](example.txt) gives North and South ten crates each. Market and Clinic each need ten. South has no eligible lane to Clinic. Sending North's stock to Market first would fill just half the orders.

| Plan | North to Market | North to Clinic | South to Market | Delivered | Cost |
| --- | ---: | ---: | ---: | ---: | ---: |
| Cheapest eligible lane first | 10 | 0 | 0 | 10 | ₹10 |
| Minimum cost at maximum volume | 0 | 10 | 10 | 20 | ₹45 |

The second plan costs more because it delivers twice as many crates. The summary reads `delivered=20 cost_paise=4500 min_cut=20`. The CLI also reports excluded lanes, quantities on each lane and unmet demand by store. Try reducing South's stock to 6 and inspect the shortfall.

## Model and input

Run `./dispatch < example.txt`. Records are whitespace-separated. Define both endpoints before their lanes. A # begins a comment. Use single-token IDs, unique within each type.

```text
depot ID stock
store ID demand deadline_minutes
lane DEPOT STORE capacity travel_minutes paise_per_crate qualified_0_or_1
```

Numbers are nonnegative integers. Limits are 500 depots, 500 stores, 50,000 lanes, 10,000 crates per quantity, 10,080 minutes per time and 10,000,000 paise per crate. A qualified lane arriving exactly at the deadline counts. Parallel lanes are allowed. Invalid input exits with status 2. Costs accumulate in 64-bit integers.

## Why this works

- Super-source edges bound stock, lane edges carry per-crate costs and store-to-sink edges bound demand. Unqualified or late lanes have zero capacity.
- Successive shortest augmenting paths send a whole bottleneck quantity at a time. Reverse edges let the solver cancel earlier decisions. In the example the next path runs through Market back to North, then on to Clinic.
- Vertex potentials make reachable residual edge costs nonnegative for Dijkstra. Each augmentation preserves minimum cost at the new flow value. When no path remains, the reachable cut certifies maximum volume. Its capacity is checked against the delivered count.
- With V vertices, E edges and A augmentations, the lazy binary heap uses O((A+1)(V+E) log(V+E)) time and O(V+E) space. A is bounded by the number of delivered crates.

[Tests](tests.cpp) compare both objectives and shipment feasibility with exhaustive enumeration on 3,000 seeded small networks. Separate cases cover large costs, reverse-edge reassignment, malformed input and unreachable stores.

**Scope.** This is a static allocation model for interchangeable crates and simultaneous departures. It assumes the supplied lane qualification and duration. It does not validate real temperature histories, route multi-stop trucks, or enforce fairness among stores with equal-cost solutions.
