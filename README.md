# City Map Navigation (Weighted Graph)

A Python program that builds a weighted graph of cities connected by roads and finds the **shortest route** between two cities using **Dijkstra's algorithm**.

## Files

| File | Description |
|------|-------------|
| `city_navigation.py` | The full implementation |
| `cities.txt` | Sample map (roads between cities) |
| `README.md` | This file |

## Input Format

One road per line: `City1 City2 distance`

```
Cairo Giza 20
Cairo Tanta 90
Cairo Suez 135
Cairo Ismailia 120
Tanta Mansoura 55
Tanta Alexandria 110
Mansoura Alexandria 175
Mansoura Damietta 70
Mansoura Port_Said 120
Ismailia Suez 90
Ismailia Port_Said 80
Giza Alexandria 210
```

- Roads are treated as two-way (undirected).
- City names with spaces must use underscores, e.g. `Port_Said`.

## How to Run

```bash
python city_navigation.py [cities_file] [source] [destination]
```

All arguments are optional. Without source/destination, the program asks for them.

```bash
python city_navigation.py cities.txt Mansoura Alexandria
```

Requires Python 3 only (no external libraries).

## Sample Output

```
Adjacency list:
  Alexandria: Tanta(110), Mansoura(175), Giza(210)
  Cairo: Giza(20), Tanta(90), Suez(135), Ismailia(120)
  Damietta: Mansoura(70)
  Giza: Cairo(20), Alexandria(210)
  Ismailia: Cairo(120), Suez(90), Port_Said(80)
  Mansoura: Tanta(55), Alexandria(175), Damietta(70), Port_Said(120)
  Port_Said: Mansoura(120), Ismailia(80)
  Suez: Cairo(135), Ismailia(90)
  Tanta: Cairo(90), Mansoura(55), Alexandria(110)

Shortest route: Mansoura -> Tanta -> Alexandria
Total distance: 165 km
```

Note that the direct road Mansoura -> Alexandria (175 km) is longer than going through Tanta (165 km), so Dijkstra picks the indirect route.

## How It Works

1. **`read_graph`** builds a weighted adjacency list: each city maps to a list of `(neighbor, distance)` pairs. Every road is added in both directions.
2. **`dijkstra`** keeps the best known distance to each city and a priority queue (`heapq`) of cities to explore. It repeatedly takes the closest unvisited city and tries to improve the distances of its neighbors. It also stores `prev[city]`, the city we came from on the best path.
3. **`build_path`** follows `prev` backwards from the destination to the source and reverses the result to get the route.
4. If the destination is never reached (distance stays infinity), the program prints that there is no route.

## Complexity

- Time: `O((V + E) log V)` using a binary heap.
- Space: `O(V + E)`.

## Notes

- Dijkstra requires non-negative distances, which is always true for roads.
- The program reports an error for unknown city names and for malformed lines in the file.
