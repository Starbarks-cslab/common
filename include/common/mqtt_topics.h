#pragma once

#include <string_view>

namespace common::mqtt {

inline constexpr std::string_view main_status = "capsule-dispenser/v1/{dispenserId}/main/status";
inline constexpr std::string_view module_status = "capsule-dispenser/v1/{dispenserId}/modules/{moduleId}/status";
inline constexpr std::string_view operation_event = "capsule-dispenser/v1/{dispenserId}/events";
inline constexpr std::string_view server_status = "capsule-dispenser/v1/server/status";
inline constexpr std::string_view server_heartbeat = "capsule-dispenser/v1/server/heartbeat";
inline constexpr std::string_view devices_changed = "capsule-dispenser/v1/server/devices/changed";

} // namespace common::mqtt
