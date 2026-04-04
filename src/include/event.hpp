#pragma once

#include <string>
#include <optional>

enum class EventType {
    CREATED,
    ACCESS,
    MODIFIED,
    DELETED,
};

struct Event {
    EventType                  ev_type_;
    std::string                ev_path_;
    std::optional<std::string> ev_aux_path_;
};
