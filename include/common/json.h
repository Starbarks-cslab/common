#pragma once

#include "common/contracts.h"
#include "common/model.h"

#include <nlohmann/json.hpp>
#include <stdexcept>

namespace common {

void to_json(nlohmann::json& json, const User& value);
void from_json(const nlohmann::json& json, User& value);
void to_json(nlohmann::json& json, const Device& value);
void from_json(const nlohmann::json& json, Device& value);
void to_json(nlohmann::json& json, const Flavor& value);
void from_json(const nlohmann::json& json, Flavor& value);
void to_json(nlohmann::json& json, const Module& value);
void from_json(const nlohmann::json& json, Module& value);
void to_json(nlohmann::json& json, const DeviceEvent& value);
void from_json(const nlohmann::json& json, DeviceEvent& value);
void to_json(nlohmann::json& json, const MainStatus& value);
void from_json(const nlohmann::json& json, MainStatus& value);
void to_json(nlohmann::json& json, const ModuleStatus& value);
void from_json(const nlohmann::json& json, ModuleStatus& value);
void to_json(nlohmann::json& json, const Warning& value);
void from_json(const nlohmann::json& json, Warning& value);
void to_json(nlohmann::json& json, const AdminAction& value);
void from_json(const nlohmann::json& json, AdminAction& value);
void to_json(nlohmann::json& json, EventType value);
void from_json(const nlohmann::json& json, EventType& value);

} // namespace common

namespace common::api {

void to_json(nlohmann::json& json, const LoginRequest& value);
void from_json(const nlohmann::json& json, LoginRequest& value);
void to_json(nlohmann::json& json, const LoginResponse& value);
void from_json(const nlohmann::json& json, LoginResponse& value);
void to_json(nlohmann::json& json, const UserCardRequest& value);
void from_json(const nlohmann::json& json, UserCardRequest& value);
void to_json(nlohmann::json& json, const UserResponse& value);
void from_json(const nlohmann::json& json, UserResponse& value);
void to_json(nlohmann::json& json, const SetBudgetRequest& value);
void from_json(const nlohmann::json& json, SetBudgetRequest& value);
void to_json(nlohmann::json& json, const BudgetResponse& value);
void from_json(const nlohmann::json& json, BudgetResponse& value);
void to_json(nlohmann::json& json, const UserBudgetResponse& value);
void from_json(const nlohmann::json& json, UserBudgetResponse& value);
void to_json(nlohmann::json& json, const DeviceRequest& value);
void from_json(const nlohmann::json& json, DeviceRequest& value);
void to_json(nlohmann::json& json, const DeviceResponse& value);
void to_json(nlohmann::json& json, const UpdateDeviceRequest& value);
void from_json(const nlohmann::json& json, UpdateDeviceRequest& value);
void to_json(nlohmann::json& json, const ModuleThresholds& value);
void from_json(const nlohmann::json& json, ModuleThresholds& value);
void to_json(nlohmann::json& json, const RealtimeSnapshot& value);
void from_json(const nlohmann::json& json, RealtimeSnapshot& value);
void to_json(nlohmann::json& json, const RealtimeResult& value);
void from_json(const nlohmann::json& json, RealtimeResult& value);
void to_json(nlohmann::json& json, const WarningResponse& value);
void from_json(const nlohmann::json& json, WarningResponse& value);
void to_json(nlohmann::json& json, const ErrorResponse& value);
void from_json(const nlohmann::json& json, ErrorResponse& value);

template <typename T>
void to_json(nlohmann::json& json, const ItemsResponse<T>& value) {
    json = nlohmann::json{{"items", value.items}};
}

template <typename T>
void from_json(const nlohmann::json& json, ItemsResponse<T>& value) {
    if (!json.is_object() || json.size() != 1 || !json.contains("items") ||
        !json.at("items").is_array()) {
        throw std::invalid_argument("Expected an object containing only an items array");
    }
    value = ItemsResponse<T>{json.at("items").template get<std::vector<T>>()};
}

} // namespace common::api
