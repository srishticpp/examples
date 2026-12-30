# collection examples

## Module purpose

Lists, sets, maps and collection algorithms

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/collection/`.

## Primary namespace

`com::srishticpp::collection`

## Start here

[`com/example/collection/lists/ArrayListDemo.cpp`](com/example/collection/lists/ArrayListDemo.cpp) — ArrayList, a growable sequence.

## Examples by capability

### algorithms

Rearrange, search and count with the Collections algorithms.

- [`com/example/collection/algorithms/CollectionsAlgorithmsDemo.cpp`](com/example/collection/algorithms/CollectionsAlgorithmsDemo.cpp) — the Collections algorithms.

### iteration

Traverse and order a collection.

- [`com/example/collection/iteration/IteratorDemo.cpp`](com/example/collection/iteration/IteratorDemo.cpp) — the uniform Iterator.
- [`com/example/collection/iteration/SortingDemo.cpp`](com/example/collection/iteration/SortingDemo.cpp) — sorting a list (Comparable & Comparator).
- [`com/example/collection/iteration/RemoveWhileIteratingDemo.cpp`](com/example/collection/iteration/RemoveWhileIteratingDemo.cpp) — removing and replacing while iterating.

### lists

Ordered, index-addressable sequences.

- [`com/example/collection/lists/ArrayListDemo.cpp`](com/example/collection/lists/ArrayListDemo.cpp) — ArrayList, a growable sequence.
- [`com/example/collection/lists/CopyOnWriteArrayListDemo.cpp`](com/example/collection/lists/CopyOnWriteArrayListDemo.cpp) — snapshot iteration with CopyOnWriteArrayList.
- [`com/example/collection/lists/LinkedListDemo.cpp`](com/example/collection/lists/LinkedListDemo.cpp) — LinkedList as a list and a deque.
- [`com/example/collection/lists/ImmutableFactoriesDemo.cpp`](com/example/collection/lists/ImmutableFactoriesDemo.cpp) — List::of, Set::of, Map::of and copyOf.

### maps

Key-to-value associations, ordered and concurrent variants included.

- [`com/example/collection/maps/ConcurrentHashMapDemo.cpp`](com/example/collection/maps/ConcurrentHashMapDemo.cpp) — ConcurrentHashMap, a thread-safe map.
- [`com/example/collection/maps/HashMapDemo.cpp`](com/example/collection/maps/HashMapDemo.cpp) — HashMap, key -> value lookups.
- [`com/example/collection/maps/LRUMapDemo.cpp`](com/example/collection/maps/LRUMapDemo.cpp) — a fixed-size LRU cache with LRUMap.
- [`com/example/collection/maps/LinkedHashMapDemo.cpp`](com/example/collection/maps/LinkedHashMapDemo.cpp) — LinkedHashMap, an insertion-ordered map.
- [`com/example/collection/maps/TreeMapDemo.cpp`](com/example/collection/maps/TreeMapDemo.cpp) — TreeMap, a sorted map.
- [`com/example/collection/maps/MapComputeDemo.cpp`](com/example/collection/maps/MapComputeDemo.cpp) — computeIfAbsent, merge and getOrDefault.

### queues

Hand work between producers and consumers.

- [`com/example/collection/queues/BlockingQueueDemo.cpp`](com/example/collection/queues/BlockingQueueDemo.cpp) — producer/consumer with a blocking queue.
- [`com/example/collection/queues/ArrayDequeDemo.cpp`](com/example/collection/queues/ArrayDequeDemo.cpp) — ArrayDeque as both a stack and a queue.
- [`com/example/collection/queues/DequeStackDemo.cpp`](com/example/collection/queues/DequeStackDemo.cpp) — a Deque as a stack and as a queue.

### sets

Membership without duplicates.

- [`com/example/collection/sets/HashSetDemo.cpp`](com/example/collection/sets/HashSetDemo.cpp) — HashSet, a set of unique elements.
- [`com/example/collection/sets/TreeSetDemo.cpp`](com/example/collection/sets/TreeSetDemo.cpp) — TreeSet, a sorted navigable set.

## APIs demonstrated

`ArrayBlockingQueue`, `ArrayDeque`, `ArrayList`, `Atomic`, `Collections`, `Comparator`, `ConcurrentHashMap`, `CopyOnWriteArrayList`, `HashCode`, `HashMap`, `HashSet`, `Integer`, `Iterator`, `LRUMap`, `LinkedHashMap`, `LinkedList`, `List`, `ListIterator`, `Map`, `Random`, `Set`, `StringBuilder`, `Thread`, `TreeMap`, `TreeSet`, `UnmodifiableList`, `UnmodifiableMap`, `UnmodifiableSet`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target CollectionArrayListDemo
../build/collection/CollectionArrayListDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/collection/CollectionArrayListDemo` becomes `../build/collection/Release/CollectionArrayListDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/collection/lists/ArrayListDemo.cpp -o CollectionArrayListDemo && ./CollectionArrayListDemo
```
