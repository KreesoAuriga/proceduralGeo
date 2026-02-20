#pragma once

#include "common.h"

inline int g_window_width_px{ 1000 };
inline int g_window_height_px{ 800 };
inline double g_mouse_position_x_px{};
inline double g_mouse_position_y_px{};
inline float g_screen_depth{ 200.0f };
inline float g_fov_degrees{ 45.0f };
inline glm::vec3 g_default_object_color{ 1.0f, 0.0f, 0.0f };
inline float g_default_ambient_weight{ 0.25f };
inline float g_default_diffuse_weight{ 0.6f };
inline float g_default_specular_weight{ 0.9f };
inline float g_default_object_shininess{ 76.0f };
inline float g_delta_time{ 1.0f/300.f };
inline glm::vec3 g_light_color{ 1.0f, 1.0f, 1.0f };

inline auto g_start_timestamp{std::chrono::high_resolution_clock::now()};
inline std::chrono::time_point<std::chrono::high_resolution_clock> g_current_timestamp{};
inline float g_current_time_seconds{0.0f};
void updateSystemTime(); // NOLINT(readability-redundant-declaration)
inline glm::vec3 g_light_position{};
void update_g_light_position(); // NOLINT(readability-redundant-declaration)
inline float g_camera_distance{};
void update_g_camera_distance(); // NOLINT(readability-redundant-declaration)
inline glm::vec3 g_view_position{};
void update_g_view_position(); // NOLINT(readability-redundant-declaration)
inline glm::mat4 g_view_matrix{};
void update_g_view_matrix(); // NOLINT(readability-redundant-declaration)
inline glm::mat4 g_projection_matrix{};
void update_g_projection_matrix(); // NOLINT(readability-redundant-declaration)

void updateRegularSystemVariables(); // NOLINT(readability-redundant-declaration)
void updatePeriodicSystemVariables(); // NOLINT(readability-redundant-declaration)
void initializeSystemVariables(); // NOLINT(readability-redundant-declaration)