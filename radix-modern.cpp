#include <vector>
#include <iostream>
#include <algorithm>
#include <array>
#include <cstdint>


//this is my first-run implementation of radix sort algorithm in c++, this is a basic radix sort that only works for positive integers, hence the unsigned int vector
//after learning the basic mechanics of the sort I wanted to build it with some more STL headers so it would be an even better implementation

void count_sort(std::vector<unsigned>& values, std::uint64_t place){

    auto digit = [place](unsigned x) {return (x/place)%10;}; //this basically extracts a digit from a number

    std::array<int, 10> count{}; //prepares buckets

    for(unsigned x : values){
        count[digit(x)]++;
    }

    //next step is the prefix sum 

    for(int d{1}; d<count.size(); d++){
        count[d] += count[d-1]; 
    }

    //now just place each number into its slot from this count_sort. We will have to run this count sort multiple times since this is just for one place

    std::vector<unsigned> output(values.size()); 

    for(auto itr{values.rbegin()}; itr != values.rend(); itr++){

        //going backwards in order to make sure the sorting of the tens place doesn't undo the sorting of the ones place and so on...
        output[--count[digit(*itr)]] = *itr;

    }


    values.swap(output); //a little bit faster than copying all elements

}

void radix_sort(std::vector<unsigned>& values){
    if(values.empty()) return;

    const unsigned largest = *std::max_element(values.begin(), values.end());

    for(std::uint64_t place{1}; largest / place > 0; place *=10){
        count_sort(values, place);
    }

    //iterating

}

int main(){

  //call the function and anything else in here

}
