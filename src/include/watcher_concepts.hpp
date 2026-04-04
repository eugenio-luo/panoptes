#pragma once

#include <concepts>
#include <stop_token>

#include "event.hpp"

template <typename Q>
concept event_queue_like = requires(Q q, typename Q::value_type v) {
    requires std::same_as<typename Q::value_type, Event>;

    q.push(v);
    { q.try_pop() } -> std::same_as<std::optional<typename Q::value_type>>;
};

template <typename P, typename Q>
concept is_event_producer = event_queue_like<Q>
    && std::constructible_from<P, Q&>
    && requires(P p, std::stop_token st) {

    { p.run( st ) } -> std::same_as<void>;
};


