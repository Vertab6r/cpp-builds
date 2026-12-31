// algorithm is the same as 2 threads but now expanded to n threads, depending on cpu capability
// benchmarked with exact same parameters and setup (Chip is Apple M5): 
// ~665 ms sorted which is ~4.3 speedup from sequential and ~1.9 from 2 thread sort respectively 
// I suspect the numbers aren't super clean due to shared memory and difference in core efficiency within the apple M5 chip
// Regardless, this is a clear speedup and performance improvement relative to the standard sequential radix sort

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

    const unsigned n = std::max(1u, std::thread::hardware_concurrency()); 
    // we use the max here cause hardware concurrency can return 0 and we need a min of +1, hence unsigned 1

    const std::size_t chunk = values.size() / n; //the amount each thread handles

    auto digit = [place](unsigned x) {return (x/place)%10;}; 
    
    auto threadcount = [&](int a, int b){
        std::array<int, 10> count{};
        for(a; a<b; a++){
            count[(digit(values[a]))]++;
        }
        return count;
    };
    
    
    std::vector<std::future<std::array<int, 10>>> futures; 
    //initalizing storage for the count values because will call async threads
    
    for(unsigned t{0}; t<n; t++){
        std::size_t begin = t*(values.size()/n); 
        std::size_t end; //we have slightly more complex logic for end because it has to handle the likely case n doesn't divide values evenly
        if (t + 1 == n) {
            end = values.size();        
        } else {
            end = (t + 1) * chunk;      
        }
        
        //call threads with begin and end as arguments. launch thread and append to vector
        futures.push_back(std::async(std::launch::async, threadcount, begin, end));
    }
    
    std::vector<std::array<int, 10>> counts; //vector to store count arrays
    
    for(std::future<std::array<int, 10>>& i : futures){
        counts.push_back(i.get());
    }
    
    
    
    std::vector<std::array<int, 10>> starts(n); //initializes vector of n 10 element arrays for each thread  
    int total = 0;                  
    
    for (int d{0}; d < 10; d++) {
        for(int i{0}; i<n; i++){
            starts[i][d] = total;
            total += counts[i][d];
        }
    }
    

    std::vector<unsigned> output(values.size()); 
    
    auto placechunks = [&](int a, int b, std::array<int, 10> start) {
        for(int i{a}; i<b; i++){
            output[start[digit(values[i])]] = values[i];
            start[digit(values[i])]++; 
        }
    };
    

    std::vector<std::thread> workers; //now we need a list of threads instead of 2 jthread calls
    
    for(int t{0}; t<n; t++){
        std::size_t begin = t*(values.size()/n); 
        std::size_t end; 
        if (t + 1 == n) {
            end = values.size();        
        } else {
            end = (t + 1) * chunk;      
        }
        workers.emplace_back(placechunks, begin, end, starts[t]);
    }
    
    for(std::thread& i : workers){
        i.join();
    } 
    //makes sure all threads actually finish lol
    
    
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
