#pragma once

#include <cassert>
#include <thread>
#include <print>

#include "watcher_concepts.hpp"

template <event_queue_like Q, template <typename> typename PT>
requires is_event_producer<PT<Q>, Q>
class Watcher {
public:
    Watcher() : w_queue_{}, w_producer_{w_queue_} {}

    ~Watcher() {
        w_thread_.request_stop();
    }

    void run(void) {
        w_thread_ = std::jthread([this](std::stop_token st) { w_producer_.run(st); } );

        for (int i = 0; i < 10; ++i) {
            auto event = w_queue_.try_pop();
            if (event) {
                std::print("{0}\n", event->ev_path_);
            } else {
                std::print("no event\n");
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

private:
    Q w_queue_;
    PT<Q> w_producer_;
    std::jthread w_thread_;
};
