# com::srishticpp::collection -- the Java-style container library: lists, maps,
# sets, deques, iteration, and the concurrent variants.
#
# Every example lives in its package tree, com/example/collection/..., as a Java
# class lives in its package; source paths are relative to this directory,
# which srishti_example makes the include root.
srishti_example(CollectionArrayListDemo            com/example/collection/lists/ArrayListDemo.cpp)
srishti_example(CollectionLinkedListDemo           com/example/collection/lists/LinkedListDemo.cpp)
srishti_example(CollectionCopyOnWriteArrayListDemo com/example/collection/lists/CopyOnWriteArrayListDemo.cpp)
srishti_example(CollectionImmutableFactoriesDemo   com/example/collection/lists/ImmutableFactoriesDemo.cpp)

srishti_example(CollectionHashMapDemo           com/example/collection/maps/HashMapDemo.cpp)
srishti_example(CollectionTreeMapDemo           com/example/collection/maps/TreeMapDemo.cpp)
srishti_example(CollectionLinkedHashMapDemo     com/example/collection/maps/LinkedHashMapDemo.cpp)
srishti_example(CollectionConcurrentHashMapDemo com/example/collection/maps/ConcurrentHashMapDemo.cpp)
srishti_example(CollectionLRUMapDemo            com/example/collection/maps/LRUMapDemo.cpp)
srishti_example(CollectionMapComputeDemo        com/example/collection/maps/MapComputeDemo.cpp)

srishti_example(CollectionHashSetDemo com/example/collection/sets/HashSetDemo.cpp)
srishti_example(CollectionTreeSetDemo com/example/collection/sets/TreeSetDemo.cpp)

srishti_example(CollectionBlockingQueueDemo       com/example/collection/queues/BlockingQueueDemo.cpp)
srishti_example(CollectionArrayDequeDemo com/example/collection/queues/ArrayDequeDemo.cpp)
srishti_example(CollectionDequeStackDemo com/example/collection/queues/DequeStackDemo.cpp)

srishti_example(CollectionIteratorDemo com/example/collection/iteration/IteratorDemo.cpp)
srishti_example(CollectionRemoveWhileIteratingDemo com/example/collection/iteration/RemoveWhileIteratingDemo.cpp)
srishti_example(CollectionSortingDemo com/example/collection/iteration/SortingDemo.cpp
                                      com/example/collection/iteration/DescendingComparator.cpp)

srishti_example(CollectionCollectionsAlgorithmsDemo com/example/collection/algorithms/CollectionsAlgorithmsDemo.cpp)
