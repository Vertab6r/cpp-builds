This folder is basically my work in parallelizing and experimenting with lsd radix sort 

1. I started with the basic implementation with std::vector and some modern STL features
2. I then moved on to a two thread implementation, desinging the parallel algorithm logic in this part
3. I then expanded that to n threads, based on std::thread::hardware_concurrency() 

Overall was a great way to learn practically applying threading 

**At the top of n-thread file READ FOR PERFORMANCE NOTES!!! Two-thread file has performance notes near the bottom.**
