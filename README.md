# MyMalloc

A simple heap memory allocator written in C.  
This is something I made for fun and is made for Linux. It is not meant to be a production-ready cross-platform tool.

## Usage
The functions `my_malloc()` and `my_free()` can be used equivalently to `malloc()` and `free()` from the standard C library

## To Do
- Coalesce adjacent free chunks.
- Align allocated chunks to the CPU word size.
- Error checking in the `my_free()` function for double freeing or invalid pointers (pointers which were not previously returned by `my_malloc()`).
- Perhaps extend this and make a garbage collector.