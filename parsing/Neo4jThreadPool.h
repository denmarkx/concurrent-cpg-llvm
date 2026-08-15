#pragma once

#include <atomic>
#include <condition_variable>
#include <functional>
#include <stop_token>
#include <thread>
#include <mutex>
#include <queue>
#include <span>

static constexpr unsigned int NumThreads = 4;
typedef std::function<void()> WorkerFunctionType;

class Neo4jThreadPool {
public:
    Neo4jThreadPool() {
        for (unsigned int i=0; i < NumThreads; i++) {
            _threads[i] = std::jthread([this](std::stop_token token) {
                while(!token.stop_requested()) {
                    WorkerFunctionType worker;

                    {
                        std::unique_lock<std::mutex> lock(_callableQueueMutex);

                        _state.wait(lock, token, [this] { 
                            return !_callables.empty();
                        });

                        if (token.stop_requested() && _callables.empty()) return;

                        worker = std::move(_callables.front());
                        _callables.pop();
                    }

                    worker();

                    // Since edges depend on nodes, there has to be some way to wait on main.
                    if (--_activeTasks == 0) {
                        std::unique_lock<std::mutex> lock(_doneMutex);
                        _doneState.notify_all();
                    }
                }
            });
        }
    }

    /*
     * For compatiability with both edge and nodes, only a closure is allowed here.
    */
    void enqueue(WorkerFunctionType worker) {
        {
            std::unique_lock<std::mutex> lock(_callableQueueMutex);
            _callables.emplace(std::move(worker));
            ++_activeTasks;
        }
        _state.notify_one();
    }

    /*
     * Holds the main thread until all threads have finished with their tasks.
    */
    void wait() {
        std::unique_lock<std::mutex> lock(_doneMutex);
        _doneState.wait(lock, [this] {
            return _activeTasks.load() == 0;
        });
    }

    ~Neo4jThreadPool() {
        for (auto &thread : _threads)
            thread.request_stop();
        _state.notify_all();
    }

private:
    std::jthread _threads[NumThreads];
    std::queue<WorkerFunctionType> _callables;
    std::mutex _callableQueueMutex;
    std::mutex _doneMutex;
    std::condition_variable_any _state;
    std::condition_variable _doneState;
    std::atomic<int> _activeTasks;
};
