  //testing with <chrono> this sort showed:
  // -sequential: 2864.4 ms 
  // -parallel 1232.76 ms
  // -2.32356x speedup
  // tested 5 times for each sort on one array of 10 million random numbers 



#include <vector>
#include <iostream>
#include <algorithm>
#include <functional> 
#include <array>
#include <cstdint>
#include <thread>
#include <atomic>
#include <future>
#include <mutex>
#include <queue>
#include <ranges>
#include <condition_variable>



void count_sort(std::vector<unsigned>& values, std::uint64_t place){

    auto digit = [place](unsigned x) {return (x/place)%10;}; 

    std::array<int, 10> count{}; 
    
    
    auto threadcount = [&](int a, int b){
        std::array<int, 10> count{};
        for(a; a<b; a++){
            count[(digit(values[a]))]++;
        }
        return count;
    };
    
    //basically this is a two thread implementation where we split by the values array itself, this can be expanded to many more threads
    
    std::future<std::array<int, 10>> fut1 = std::async(std::launch::async, threadcount, 0, values.size()/2);
    std::future<std::array<int, 10>> fut2 = std::async(std::launch::async, threadcount, values.size()/2, values.size());
    
    std::array<int, 10> count1 = fut1.get();
    std::array<int, 10> count2 = fut2.get();
    
    
    std::array<int, 10> start1{};   // where thread 1 starts each digit
    std::array<int, 10> start2{};   // where thread 2 starts each digit
    int total = 0;                  // positions used so far
    
    for (int d{0}; d < 10; d++) {
        start1[d] = total;
        total += count1[d];
        start2[d] = total;
        total += count2[d];
    }
    
    //sets up our next parallelized step, which is placing values into final array for this digit's count sort
    
    std::vector<unsigned> output(values.size()); 
    
    auto placechunks = [&](int a, int b, std::array<int, 10> start) {
        for(int i{a}; i<b; i++){
            output[start[digit(values[i])]] = values[i];
            start[digit(values[i])]++; 
        }
    };
    
    
    //now calling second set of threads
    
    {
        
        std::jthread c(placechunks, 0, values.size()/2, start1);
        std::jthread d(placechunks, values.size()/2, values.size(), start2);
        
        
    }
    
    
    values.swap(output); 

}

void radix_sort(std::vector<unsigned>& values){
    if(values.empty()) return;

    const unsigned largest = *std::max_element(values.begin(), values.end());

    for(std::uint64_t place{1}; largest / place > 0; place *=10){
        count_sort(values, place);
    }

    

}

int main(){

  //call whatever sort you want
  
  return 0; 

}
