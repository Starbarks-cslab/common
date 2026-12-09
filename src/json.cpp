#include "common/json.h"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {

using Json = nlohmann::json;

[[noreturn]] void invalid(const std::string& field, const char* reason) {
    throw std::invalid_argument("JSON field " + field + " " + reason);
}

std::string text(const Json& json, const char* field) {
    const auto& value = json.at(field);
    if (!value.is_string()) invalid(field, "must be a string");
    auto result = value.get<std::string>();
    if (result.empty()) invalid(field, "must not be empty");
    return result;
}

std::int64_t integer(const Json& json, const char* field, std::int64_t minimum = 0) {
    const auto& value = json.at(field);
    if (!value.is_number_integer()) invalid(field, "must be an integer");
    if (value.is_number_unsigned() &&
        value.get<std::uint64_t>() > static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
        invalid(field, "is out of range");
    }
    const auto result = value.get<std::int64_t>();
    if (result < minimum) invalid(field, "is below the minimum");
    return result;
}

double number(const Json& json, const char* field) {
    const auto& value = json.at(field);
    if (!value.is_number()) invalid(field, "must be a number");
    const double result = value.get<double>();
    if (!std::isfinite(result) || result < 0) invalid(field, "must be finite and nonnegative");
    return result;
}

bool boolean(const Json& json, const char* field, bool default_value) {
    if (!json.contains(field)) return default_value;
    const auto& value = json.at(field);
    if (!value.is_boolean()) invalid(field, "must be a boolean");
    return value.get<bool>();
}

std::optional<std::string> optionalText(const Json& json, const char* field) {
    if (!json.contains(field) || json.at(field).is_null()) return std::nullopt;
    return text(json, field);
}

std::optional<double> optionalNumber(const Json& json, const char* field) {
    if (!json.contains(field) || json.at(field).is_null()) return std::nullopt;
    return number(json, field);
}

std::string choice(const Json& json, const char* field,
                   std::initializer_list<std::string_view> choices, const char* default_value = nullptr) {
    const auto result = !json.contains(field) && default_value ? std::string(default_value) : text(json, field);
    if (std::find(choices.begin(), choices.end(), result) == choices.end()) {
        invalid(field, "has an unsupported value");
    }
    return result;
}

void shape(const Json& json, std::initializer_list<std::string_view> fields) {
    if (!json.is_object()) throw std::invalid_argument("Expected a JSON object");
    for (const auto& item : json.items()) {
        if (std::find(fields.begin(), fields.end(), item.key()) == fields.end()) {
            invalid(item.key(), "is not allowed");
        }
    }
}

template <typename T>
void optionalField(Json& json, const char* field, const std::optional<T>& value) {
    if (value) json[field] = *value;
}

template <typename T>
void assignValidated(Json& output, Json candidate, const T&) {
    T checked{};
    from_json(candidate, checked);
    output = std::move(candidate);
}

} // namespace

namespace common {

void to_json(Json& json, const User& u) {
    assignValidated(json, {{"userId", u.id}, {"name", u.name}, {"cardIdentifier", u.nfc_key},
                          {"capsuleBudget", u.capsule_budget}, {"isAdmin", u.is_admin}, {"isActive", u.is_active}}, u);
}
void from_json(const Json& json, User& u) {
    u = {text(json, "userId"), text(json, "name"), text(json, "cardIdentifier"),
         integer(json, "capsuleBudget"), boolean(json, "isAdmin", false), boolean(json, "isActive", true)};
}

void to_json(Json& json, const Device& d) {
    Json candidate{{"deviceId", d.device_id}, {"name", d.name},
                   {"connection", d.connection}, {"serviceState", d.service_state}};
    optionalField(candidate, "fault", d.fault);
    optionalField(candidate, "lastStatus", d.last_status);
    assignValidated(json, std::move(candidate), d);
}
void from_json(const Json& json, Device& d) {
    d = {text(json, "deviceId"), text(json, "name"),
         choice(json, "connection", {"unknown", "primary", "fallback", "offline"}, "unknown"),
         optionalText(json, "fault"), optionalText(json, "lastStatus"),
         choice(json, "serviceState", {"enabled", "disabled"}, "enabled")};
}

void to_json(Json& json, const Flavor& f) {
    assignValidated(json, {{"flavorId", f.flavor_id}, {"name", f.name}, {"isActive", f.is_active}}, f);
}
void from_json(const Json& json, Flavor& f) {
    f = {text(json, "flavorId"), text(json, "name"), boolean(json, "isActive", true)};
}

void to_json(Json& json, const Module& m) {
    Json candidate{{"moduleId", m.module_id}, {"flavorId", m.capsule_id},
                   {"lowStockThreshold", m.lowstock_threshold}, {"unitWeight", m.unit_weight},
                   {"sensorTolerance", m.sensor_tolerance},
                   {"verificationIntervalSeconds", m.verification_interval_seconds}, {"retryLimit", m.retry_limit},
                   {"stockState", m.stock_state}, {"state", m.state}};
    optionalField(candidate, "weightGrams", m.weight_grams);
    optionalField(candidate, "weightObservedAt", m.weight_observed_at);
    optionalField(candidate, "fault", m.fault);
    optionalField(candidate, "lastStatus", m.last_status);
    assignValidated(json, std::move(candidate), m);
}
void from_json(const Json& json, Module& m) {
    Module candidate{text(json, "moduleId"), text(json, "flavorId"), integer(json, "lowStockThreshold"),
                     number(json, "unitWeight"), number(json, "sensorTolerance"),
                     integer(json, "verificationIntervalSeconds", 1), integer(json, "retryLimit"),
                     optionalNumber(json, "weightGrams"), optionalText(json, "weightObservedAt"),
                     choice(json, "stockState", {"unknown", "confirmed", "uncertain"}, "unknown"),
                     choice(json, "state", {"unknown", "idle", "dispensing", "fault"}, "unknown"),
                     optionalText(json, "fault"), optionalText(json, "lastStatus")};
    if (candidate.unit_weight == 0) invalid("unitWeight", "must be positive");
    if (candidate.weight_grams.has_value() != candidate.weight_observed_at.has_value()) {
        invalid("weightGrams", "must be accompanied by weightObservedAt");
    }
    if (candidate.stock_state == "confirmed" && !candidate.weight_grams) {
        invalid("stockState", "requires a weight observation when confirmed");
    }
    m = std::move(candidate);
}

void to_json(Json& json, EventType type) { json = to_string(type); }
void from_json(const Json& json, EventType& type) {
    if (!json.is_string()) throw std::invalid_argument("Device event kind must be a string");
    type = event_type_from_string(json.get<std::string>());
}

void to_json(Json& json, const DeviceEvent& e) {
    Json candidate{{"eventId", e.event_id}, {"dispenserId", e.device_id}, {"moduleId", e.module_id},
                   {"kind", to_string(e.event_type)}, {"timestamp", e.timestamp},
                   {"flavorId", e.flavor_id}, {"quantity", e.quantity}};
    optionalField(candidate, "cardIdentifier", e.card_identifier);
    optionalField(candidate, "fault", e.fault);
    json = std::move(candidate);
}
void from_json(const Json& json, DeviceEvent& e) {
    shape(json, {"eventId", "dispenserId", "moduleId", "kind", "timestamp",
                 "cardIdentifier", "flavorId", "quantity", "fault"});
    DeviceEvent candidate{text(json, "eventId"), text(json, "dispenserId"), text(json, "moduleId"),
                          event_type_from_string(text(json, "kind")), text(json, "timestamp"),
                          optionalText(json, "cardIdentifier"), std::nullopt,
                          text(json, "flavorId"), integer(json, "quantity"), optionalText(json, "fault")};
    switch (candidate.event_type) {
    case EventType::DispenseSucceeded:
    case EventType::DispenseFailed:
        if (!candidate.card_identifier) invalid("kind", "requires cardIdentifier");
        if (candidate.quantity != (candidate.event_type == EventType::DispenseSucceeded ? 1 : 0)) {
            invalid("quantity", "does not match the dispense outcome");
        }
        break;
    case EventType::RefillConfirmed:
        if (candidate.card_identifier) invalid("cardIdentifier", "is only allowed for dispense outcomes");
        if (candidate.quantity == 0) invalid("quantity", "must be positive for refills");
        break;
    case EventType::FaultRaised:
    case EventType::FaultCleared:
        if (candidate.card_identifier) invalid("cardIdentifier", "is only allowed for dispense outcomes");
        if (candidate.quantity != 0) invalid("quantity", "must be zero for faults");
        break;
    }
    e = std::move(candidate);
}

void to_json(Json& json, const MainStatus& status) {
    assignValidated(json, {{"dispenserId", status.device_id}, {"timestamp", status.timestamp},
                          {"connection", status.connection}, {"fault", status.fault}}, status);
}
void from_json(const Json& json, MainStatus& status) {
    shape(json, {"dispenserId", "timestamp", "connection", "fault"});
    MainStatus candidate{text(json, "dispenserId"), text(json, "timestamp"),
                         choice(json, "connection", {"primary", "fallback", "offline"}),
                         text(json, "fault")};
    if (candidate.fault.find('\0') != std::string::npos) {
        invalid("fault", "must not contain NUL bytes");
    }
    status = std::move(candidate);
}

void to_json(Json& json, const ModuleStatus& status) {
    Json candidate{{"dispenserId", status.device_id}, {"moduleId", status.module_id},
                   {"timestamp", status.timestamp}, {"flavorId", status.flavor_id},
                   {"weightGrams", status.weight_grams}, {"state", status.state}};
    optionalField(candidate, "fault", status.fault);
    assignValidated(json, std::move(candidate), status);
}
void from_json(const Json& json, ModuleStatus& status) {
    shape(json, {"dispenserId", "moduleId", "timestamp", "flavorId",
                 "weightGrams", "state", "fault"});
    ModuleStatus candidate{text(json, "dispenserId"), text(json, "moduleId"),
                           text(json, "timestamp"), text(json, "flavorId"),
                           number(json, "weightGrams"),
                           choice(json, "state", {"idle", "dispensing", "fault"}),
                           optionalText(json, "fault")};
    if ((candidate.state == "fault") != candidate.fault.has_value()) {
        invalid("fault", "must be present only when state is fault");
    }
    status = std::move(candidate);
}

void to_json(Json& json, const Warning& w) {
    Json candidate{{"warningId", w.warning_id}, {"deviceId", w.device_id}, {"type", w.type},
                   {"status", w.status}, {"message", w.message},
                   {"createdAt", w.created_at}, {"updatedAt", w.updated_at}};
    optionalField(candidate, "moduleId", w.module_id);
    assignValidated(json, std::move(candidate), w);
}
void from_json(const Json& json, Warning& w) {
    w = {text(json, "warningId"), text(json, "deviceId"), optionalText(json, "moduleId"),
         text(json, "type"), choice(json, "status", {"active", "resolved"}), text(json, "message"),
         text(json, "createdAt"), text(json, "updatedAt")};
}

void to_json(Json& json, const AdminAction& a) {
    assignValidated(json, {{"actionId", a.action_id}, {"adminId", a.admin_id}, {"action", a.action},
                          {"targetType", a.target_type}, {"targetId", a.target_id}, {"timestamp", a.timestamp}}, a);
}
void from_json(const Json& json, AdminAction& a) {
    a = {text(json, "actionId"), text(json, "adminId"), text(json, "action"),
         text(json, "targetType"), text(json, "targetId"), text(json, "timestamp")};
}

} // namespace common

namespace common::api {

void to_json(Json& json, const LoginRequest& r) {
    assignValidated(json, {{"cardCredential", r.card_credential}}, r);
}
void from_json(const Json& json, LoginRequest& r) {
    shape(json, {"cardCredential"});
    r = {text(json, "cardCredential")};
}
void to_json(Json& json, const LoginResponse& r) {
    assignValidated(json, {{"accessToken", r.access_token}, {"userId", r.user_id}}, r);
}
void from_json(const Json& json, LoginResponse& r) {
    shape(json, {"accessToken", "userId"});
    r = {text(json, "accessToken"), text(json, "userId")};
}
void to_json(Json& json, const UserCardRequest& r) {
    assignValidated(json, {{"cardIdentifier", r.card_identifier}}, r);
}
void from_json(const Json& json, UserCardRequest& r) {
    shape(json, {"cardIdentifier"});
    r = {text(json, "cardIdentifier")};
}
void to_json(Json& json, const UserResponse& r) {
    assignValidated(json, {{"userId", r.user_id}, {"name", r.name}, {"cardIdentifier", r.card_identifier},
                           {"capsuleBudget", r.capsule_budget}, {"isAdmin", r.is_admin},
                           {"isActive", r.is_active}}, r);
}
void from_json(const Json& json, UserResponse& r) {
    shape(json, {"userId", "name", "cardIdentifier", "capsuleBudget", "isAdmin", "isActive"});
    if (!json.contains("isAdmin") || !json.contains("isActive")) {
        throw std::invalid_argument("User response requires isAdmin and isActive");
    }
    r = {text(json, "userId"), text(json, "name"), text(json, "cardIdentifier"),
         integer(json, "capsuleBudget"), boolean(json, "isAdmin", false), boolean(json, "isActive", false)};
}
void to_json(Json& json, const SetBudgetRequest& r) {
    assignValidated(json, {{"capsuleBudget", r.capsule_budget}}, r);
}
void from_json(const Json& json, SetBudgetRequest& r) {
    shape(json, {"capsuleBudget"});
    r = {integer(json, "capsuleBudget")};
}
void to_json(Json& json, const BudgetResponse& r) {
    assignValidated(json, {{"remainingCapsules", r.remaining_capsules}}, r);
}
void from_json(const Json& json, BudgetResponse& r) {
    shape(json, {"remainingCapsules"});
    r = {integer(json, "remainingCapsules")};
}
void to_json(Json& json, const UserBudgetResponse& r) {
    assignValidated(json, {{"userId", r.user_id}, {"remainingCapsules", r.remaining_capsules}}, r);
}
void from_json(const Json& json, UserBudgetResponse& r) {
    shape(json, {"userId", "remainingCapsules"});
    r = {text(json, "userId"), integer(json, "remainingCapsules")};
}
void to_json(Json& json, const DeviceRequest& r) {
    assignValidated(json, {{"deviceId", r.device_id}, {"name", r.name}, {"deviceKey", r.device_key}}, r);
}
void from_json(const Json& json, DeviceRequest& r) {
    shape(json, {"deviceId", "name", "deviceKey"});
    r = {text(json, "deviceId"), text(json, "name"), text(json, "deviceKey")};
}
void to_json(Json& json, const DeviceResponse& r) {
    json = {{"deviceId", r.device_id}, {"name", r.name}};
}
void to_json(Json& json, const UpdateDeviceRequest& r) {
    Json candidate{{"name", r.name}};
    optionalField(candidate, "deviceKey", r.device_key);
    assignValidated(json, std::move(candidate), r);
}
void from_json(const Json& json, UpdateDeviceRequest& r) {
    shape(json, {"name", "deviceKey"});
    r = {text(json, "name"), optionalText(json, "deviceKey")};
}
void to_json(Json& json, const ModuleThresholds& r) {
    assignValidated(json, {{"lowStockThreshold", r.low_stock_threshold},
                          {"sensorTolerance", r.sensor_tolerance},
                          {"verificationIntervalSeconds", r.verification_interval_seconds}}, r);
}
void from_json(const Json& json, ModuleThresholds& r) {
    shape(json, {"lowStockThreshold", "sensorTolerance", "verificationIntervalSeconds"});
    r = {integer(json, "lowStockThreshold"), number(json, "sensorTolerance"),
         integer(json, "verificationIntervalSeconds", 1)};
}
void to_json(Json& json, const RealtimeSnapshot& r) {
    assignValidated(json, {{"device", r.device}, {"modules", r.modules}}, r);
}
void from_json(const Json& json, RealtimeSnapshot& r) {
    shape(json, {"device", "modules"});
    r = {json.at("device").get<common::Device>(), json.at("modules").get<std::vector<common::Module>>()};
}
void to_json(Json& json, const RealtimeResult& r) {
    assignValidated(json, {{"result", r.result}}, r);
}
void from_json(const Json& json, RealtimeResult& r) {
    shape(json, {"result"});
    r = {choice(json, "result", {"applied", "stale", "duplicate"})};
}
void to_json(Json& json, const WarningResponse& r) {
    assignValidated(json, {{"type", r.type}, {"status", r.status}, {"message", r.message}}, r);
}
void from_json(const Json& json, WarningResponse& r) {
    shape(json, {"type", "status", "message"});
    r = {text(json, "type"), choice(json, "status", {"ACTIVE", "RESOLVED"}), text(json, "message")};
}
void to_json(Json& json, const ErrorResponse& r) {
    assignValidated(json, {{"error", r.error}}, r);
}
void from_json(const Json& json, ErrorResponse& r) {
    shape(json, {"error"});
    r = {text(json, "error")};
}

} // namespace common::api
