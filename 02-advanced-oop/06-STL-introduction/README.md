# Standard Template Library (STL)

It is at the heart of the standard library for C++.

It providdes fast and containers and algorithms. It relies heavily on templates. Almost very component is a template.

## Core Components:

-  The container classes, algorithms & iteratord.

    + The container classes represent data.
    + The algorithms represent operation on the data.
    + Iterators serve as the glue between the containers and algorithms.

There are also classes for concurrency, random numbers, regular expressions, utilities, etc.

### Why is STL so important?
Leads to quicker development time, as you don't have to implement the data structures and algorithms on your own. They are already implemented and they have been written by experts:

So, they are: Realiable, Portable, Efficient and Fast, Accurate, Readable code, and Lower maintenance cost.

# Example of Container

Like arrays, vectors, list, deque, set, multiset, map, etc.

They all have a default constructor, uniform initialization constructor, copy constructor, iterator consturctor, size(), clear(), begin(), end(), default allocator, etc.

# Iterators

It is a pointer like object and it is used to access elements by their position.

It provides overloaded operators, such as ++, --, *(acces the element inside the container and modify it), etc.

The instance of the iterator is created through begin() and end() functions which are present in all containers.

# std::array
It is a sequence container. It is a thin wrapper over C-style static array. It supports iterators, knowns about its size, provides random acces and can be used with C functions, but it cannot grow.

Example:

#include <array>
void Array(){
    std::array<int, 5> arr;
}

# std::vector
It is also a sequence container. It behaves like a dynamic array, that means, it grows automatically. It is efficient for addition/removal of elements at the end. 

Because it is internally implemented as an array, it provides random acces. However, it is not good for insertion and deletion anywhere except at the end.

Example:
#include <vector>
void Vector(){
    std::cector<int> vec;
}

# std::deque
It is also a sequence container. Deque is short for double-ended queue, and it is very similar to the vector, excpet that in a deque you can add elements from both the ends. So, it is efficient for addition and removal from both the ends.

The deque can also grown automaticalaly and provides random access. But just like a vector, it is not good for insertion and deletion except at the ends.

It is communly used for implementing queues. 

Example:
#include <deque>
void Deque(){
    std::deque<int> dek;
}

# std::list 
It is also a sequence container. The list is implemented as a two way linked list. It consists of nodes and each node has a pointer to the next and the previous node. This way, you can transverse the list in forward and backward direction.

List is efficient for insertion and deletion operations and these operations can be performed anywhere in the list. 

Because of the structure of the list, it does not provide random access.

Example:
#include <list>

void List(){
    std::list<int> list1;
}

# std::forward_list
It is also a sequence container. It is exactly the same as the lsit, but you can only travel forward. It is implemented as one one-way linked list, that means each node has only a forward pointer. Therefore, you can traverse only in the forward direction.

It is extremly small, and consecuently has a smaller memory footprint. It is quite efficient for insertion and deletion anywhere in the list, but it does not have any support for size.

When elements are added in the forward list, they are always added at the front. So, when you access a element, you will get them in the reverse order, in which they added to the list.

Example:
#include <forward_list>
void ForwardList(){
    std::forward_list<int> flist;
}

# std::set & std::multiset
It is an associative container. A set it is internally implemented as a binary tree. Therefore, the elements are always stored in a sorted order. For sorting, the set uses the comparison operators, less and greater.

In set, the value itself acts as the key. Set provides support for fast searches and look up, but it does not provide random access. The elements in the set can not be modified directly.

Set do not allow duplicates, but multiset does
std::multiset<int> mset;

How to search in a multiset -> 
auto found = s.equal_range(3)
It return a (x,y) -> where the x is the first element 3 and the y is the last

# set::map & std::multi_map
It is an associative container. These containers are also implemented as binary trees.

Map is useful when you do not want to sort based on the value, but rather you want to sort based on a key.

A map store a pair object, and each pair object contains a key and a value. The elements are then stored in sorted order, based on the key.

Maps also provides support for fast search and look up. But it does not provide random access. Just like in set, the keys in the map can not be modified directly, but values can.

A map does not allow duplicates key, but the multi_map does.
It also supports the operator equal_range(), so you can search for all equivalent keys.

# Unordered Containers
It is an associative containers that are internally implemented as hash tables.

The values in a unordered containers are hashed. That means the hash acts as a key for the value when it is stored inside the container, but the elements are stored in undefined order.

They provide support for fast search, insertion, deletion, but these operations may degrade over a period of time. 

They are two types of unordered containes:

+ std::unordered_set -> Store values that are as key for hashing.
+ std::unordered_map -> Store pair objects. The first part of the pair is used to compute the hash. It does not allow duplicates -> use unordered_multimap

Iterator here are constant, that mean you cannot modify the value through the iterator.
 

## Implementations

A hash table can be implemented in different ways.

In a simple implementation, the hash table is a dynamic array and each position, inside the array is known as a bucket or a slot. When an element is inserted inside the hash table, it passes through a hash function. Then the hash function computes a hash based on the elements values, and the result is a key or an index. That index represents the position inside the hast table where the element will be stored.

For example, if we insert the element e, the hash function may generate the key 0. So, the element may be stored in position 0 (the first one of the hash table).

It can occur collisions, as a new element can be assigned the same has. But depending of the implementation, it can be avoid. Some of them, added a link list. So, the position 0 can store lost of values.

If they are many collisions, it will degrade its performance.
Operations such as search and insert will requiere more time.
These will depend on the load factor.

# Complexity

It is the amount of time taken by an algorithm to run for input size n. It is communly represented through a notation called Big-O notation:
 + O(1) -> Represents constant time.
 + O(n) -> Represents linear time. [Depends on the number of elements]

 The Big-O notation only gives a rough idea about the performance of an algorithm. But it is still useful when the input size is large.

In summary of the STL elements:

+ Veector is good for random access, but insertion and deletion.
+ Use the deque when you want to push or remove the elements form both the ends, not not in the middle.
+ List is favorable when you want to frequently inserts and delete elements at any position in the list.
+ If memory is contrained, then you can use a forward_list.
+ Use associative containes if you look up and search is important for your application.
+ If sorting is requiered, then go for a set and map. Otherwise, you should use unordered containers, because the performance better in search operations.

# Commun Algorithms form STL

The algorithms represents the operations that can be performed on the containers data.

We normally will store user-defined object in the containers! 
Why?
+ The compiler may define certain rules for user defined objects if they have to be stored in containers.
+ These are mostly about certain operators that have to be overloaded for the user objects.
+ Generally, your objects should have the following operator overloaded: < > ! = ==
+ These operator are internly used by various containers for sorting and searching.
+ However, these are not always requiered because you can implement the same functionality by writing a function object.


STL provides algorithms for common tasks, like: sorting, removing, searching, numeric, etc. These algorithms are more optimized than handwritten loops, so USE THEM! Also, they work with all the container regardless of the data type inside the container.

One advantage with the STL algorithms is that they can be customized through user-defined operations. This operations appears as function callback or function objects.

Some containers may provide specialized version of algorithms. For example: 
- list provides: sort & remove.
- associative containers provides: lower_bound, upper_bound, find, etc.
