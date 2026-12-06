#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace common {

struct User {
    std::string id;
    std::string name;
    std::string nfc_key;
    std::int64_t capsule_budget;
    bool is_admin;
    bool is_active = true;
    bool operator==(const User&) const = default;
};

struct Device {
    std::string device_id;
    std::string name;
    std::string connection = "unknown";
    std::optional<std::string> fault;
    std::optional<std::string> last_status;
    std::string service_state = "enabled";
    bool operator==(const Device&) const = default;
};

struct Flavor {
    std::string flavor_id;
    std::string name;
    bool is_active = true;
    bool operator==(const Flavor&) const = default;
};

struct Module {
    std::string module_id;
    std::string capsule_id;
    std::int64_t lowstock_threshold;
    double unit_weight;
    double sensor_tolerance;
    std::int64_t verification_interval_seconds;
    std::int64_t retry_limit;
    std::optional<double> weight_grams;
    std::optional<std::string> weight_observed_at;
    std::string stock_state = "unknown";
    std::string state = "unknown";
    std::optional<std::string> fault;
    std::optional<std::string> last_status;
    bool operator==(const Module&) const = default;
};

enum class EventType {
    DispenseSucceeded,
    DispenseFailed,
    RefillConfirmed,
    FaultRaised,
    FaultCleared
};

std::string_view to_string(EventType type);
EventType event_type_from_string(std::string_view value);

struct DeviceEvent {
    std::string event_id;
    std::string device_id;
    std::string module_id;
    EventType event_type;
    std::string timestamp;
    std::optional<std::string> card_identifier;
    std::optional<std::string> user_id;
    std::string flavor_id;
    std::int64_t quantity;
    std::optional<std::string> fault;
    bool operator==(const DeviceEvent&) const = default;
};

struct MainStatus {
    std::string device_id;
    std::string timestamp;
    std::string connection;
    std::string fault;
    bool operator==(const MainStatus&) const = default;
};

struct ModuleStatus {
    std::string device_id;
    std::string module_id;
    std::string timestamp;
    std::string flavor_id;
    double weight_grams;
    std::string state;
    std::optional<std::string> fault;
    bool operator==(const ModuleStatus&) const = default;
};

struct Warning {
    std::string warning_id;
    std::string device_id;
    std::optional<std::string> module_id;
    std::string type;
    std::string status;
    std::string message;
    std::string created_at;
    std::string updated_at;
    bool operator==(const Warning&) const = default;
};

struct AdminAction {
    std::string action_id;
    std::string admin_id;
    std::string action;
    std::string target_type;
    std::string target_id;
    std::string timestamp;
    bool operator==(const AdminAction&) const = default;
};

} // namespace common
