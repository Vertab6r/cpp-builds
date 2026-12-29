
#include <vector>
#include <iostream>
#include <algorithm>
#include <array>
#include <cstdint>
#include <thread>
#include <atomic>
#include <future>
#include <mutex>
#include <queue>
#include <ranges>
#include <condition_variable>


// void threadcount(int a, int b){
    
    
//     std::array<int, 10> count{};
//     for(int i : std::views::iota(a,b+1)){
//         count[]
//     }
    
    
    
// } note for tomorrow: probably use an inline lambda instead for this function


void count_sort(std::vector<unsigned>& values, std::uint64_t place){

    auto digit = [place](unsigned x) {return (x/place)%10;}; 

    std::array<int, 10> count{}; 

    for(unsigned x : values){
        count[digit(x)]++;
    }

  

    for(int d{1}; d<count.size(); d++){
        count[d] += count[d-1]; 
    }

   

    std::vector<unsigned> output(values.size()); 

    for(auto itr{values.rbegin()}; itr != values.rend(); itr++){

        .
        output[--count[digit(*itr)]] = *itr;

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

  

}
