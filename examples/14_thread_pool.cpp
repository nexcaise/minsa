// A worker pool with delayed, cancellable callbacks.
#include <iostream>
#include <thread>

#include "minsa/api/Minsa.h"

using namespace std::chrono_literals;

int main() {
    minsa::thread::ThreadPoolExecutor pool("ExamplePool", 2);

    pool.execute([] { std::cout << "ran on " << minsa::thread::getThreadName().value_or("?") << '\n'; });
    pool.executeAfter([] { std::cout << "after 100 ms\n"; }, 100ms);
    auto never = pool.executeAfter([] { std::cout << "never printed\n"; }, 150ms);
    never->cancel();

    std::this_thread::sleep_for(300ms);
    return 0;
}
