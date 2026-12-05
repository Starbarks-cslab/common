#include "common/model.h"

#include <stdexcept>

namespace common {

std::string_view to_string(EventType type) {
    switch (type) {
    case EventType::DispenseSucceeded: return "dispenseSucceeded";
    case EventType::DispenseFailed: return "dispenseFailed";
    case EventType::RefillConfirmed: return "refillConfirmed";
    case EventType::FaultRaised: return "faultRaised";
    case EventType::FaultCleared: return "faultCleared";
    }
    throw std::invalid_argument("Invalid device event type");
}

EventType event_type_from_string(std::string_view value) {
    if (value == "dispenseSucceeded") return EventType::DispenseSucceeded;
    if (value == "dispenseFailed") return EventType::DispenseFailed;
    if (value == "refillConfirmed") return EventType::RefillConfirmed;
    if (value == "faultRaised") return EventType::FaultRaised;
    if (value == "faultCleared") return EventType::FaultCleared;
    throw std::invalid_argument("Invalid device event type");
}

} // namespace common
