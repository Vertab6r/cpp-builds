//The question: 

// Final problem: a work queue
// - One producer puts the numbers 1 to 100 into a shared queue.
// - Two workers take numbers out and add each one's square to a shared total.
// - A worker with nothing to do sleeps (no busy-waiting).
// - Both workers exit once all the work is done.
// - main prints the total: 338350.

// My solution (compiled correctly without any data race issues): 

#include <iostream>
#include <thread>
#include <atomic>
#include <future>
#include <mutex>
#include <queue>
#include <ranges>
#include <condition_variable>

class Task {

private:

	static inline std::mutex m;
	static inline std::condition_variable cv;
	static inline std::queue<int> q;
	static inline bool cond{false};

public:

	static void producer() {

		for(int i : std::views::iota(1,101)) {
			std::lock_guard<std::mutex> g(m);
			q.push(i);
			cv.notify_all();
		}

		{
			std::lock_guard<std::mutex> h(m);
			cond = true;
		}
		cv.notify_all();
	}

	static void worker(std::atomic<int>& total) {

		while(true) {
			std::unique_lock<std::mutex> lock(m);
			cv.wait(lock, [] {return !q.empty() || cond;});
			{

				if(cond && q.empty()) {
					break;
				} else {
					int j{q.front()};
					q.pop();
					lock.unlock(); //we can do this since total is atomic
					total += (j*j);
				}


			}




		}

	}


};

int main() {

	std::atomic<int> total{0};

	{

		std::jthread a(&Task::producer);
		std::jthread b(&Task::worker, std::ref(total));
		std::jthread c(&Task::worker, std::ref(total));

	}

	std::cout << total;
	return 0;

}



