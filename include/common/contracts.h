#pragma once

#include "common/model.h"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace common::api {

struct LoginRequest {
    std::string card_credential;
    bool operator==(const LoginRequest&) const = default;
};

struct LoginResponse {
    std::string access_token;
    std::string user_id;
    bool operator==(const LoginResponse&) const = default;
};

struct UserCardRequest {
    std::string card_identifier;
    bool operator==(const UserCardRequest&) const = default;
};

struct UserResponse {
    std::string user_id;
    std::string name;
    std::string card_identifier;
    std::int64_t capsule_budget;
    bool is_admin;
    bool is_active;
    bool operator==(const UserResponse&) const = default;
};

struct SetBudgetRequest {
    std::int64_t capsule_budget;
    bool operator==(const SetBudgetRequest&) const = default;
};

struct BudgetResponse {
    std::int64_t remaining_capsules;
    bool operator==(const BudgetResponse&) const = default;
};

struct UserBudgetResponse {
    std::string user_id;
    std::int64_t remaining_capsules;
    bool operator==(const UserBudgetResponse&) const = default;
};

struct DeviceRequest {
    std::string device_id;
    std::string name;
    std::string device_key;
    bool operator==(const DeviceRequest&) const = default;
};

struct DeviceResponse {
    std::string device_id;
    std::string name;
    bool operator==(const DeviceResponse&) const = default;
};

struct UpdateDeviceRequest {
    std::string name;
    std::optional<std::string> device_key;
    bool operator==(const UpdateDeviceRequest&) const = default;
};

struct ModuleThresholds {
    std::int64_t low_stock_threshold;
    double sensor_tolerance;
    std::int64_t verification_interval_seconds;
    bool operator==(const ModuleThresholds&) const = default;
};

struct RealtimeSnapshot {
    common::Device device;
    std::vector<common::Module> modules;
    bool operator==(const RealtimeSnapshot&) const = default;
};

struct RealtimeResult {
    std::string result;
    bool operator==(const RealtimeResult&) const = default;
};

struct WarningResponse {
    std::string type;
    std::string status;
    std::string message;
    bool operator==(const WarningResponse&) const = default;
};

struct ErrorResponse {
    std::string error;
    bool operator==(const ErrorResponse&) const = default;
};

template <typename T>
struct ItemsResponse {
    std::vector<T> items;
    bool operator==(const ItemsResponse&) const = default;
};

} // namespace common::api
