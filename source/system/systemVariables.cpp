#include "systemVariables.h"

void updateSystemTime()
{
    g_current_timestamp = std::chrono::high_resolution_clock::now();
    g_current_time_seconds = std::chrono::duration<float>(g_current_timestamp-g_start_timestamp).count();
}
void update_g_light_position()
{
    g_light_position.x = static_cast<float>(g_window_width_px)/2.0f;
    g_light_position.y = static_cast<float>(g_window_height_px)/2.0f;
    g_light_position.z = 100.0f;
}
void update_g_camera_distance()
{
    g_camera_distance = static_cast<float>(g_window_height_px) / (2*glm::tan(glm::radians(g_fov_degrees)/2));
}
void update_g_view_position()
{
    g_view_position.x = static_cast<float>(g_window_width_px)/2.0f;
    g_view_position.y = static_cast<float>(g_window_height_px)/2.0f;
    g_view_position.z = g_camera_distance;
}
void update_g_view_matrix()
{
   g_view_matrix = glm::lookAt(
   g_view_position,
   glm::vec3{g_window_width_px/2, g_window_height_px/2, 0},
   glm::vec3{0, 1, 0});
}
void update_g_projection_matrix()
{
    g_projection_matrix = glm::perspective(
    glm::radians(g_fov_degrees),
    static_cast<float>(g_window_width_px) / static_cast<float>(g_window_height_px),
    g_camera_distance,
    g_camera_distance + g_screen_depth + 1.0f);
}
void updateRegularSystemVariables()
{
    updateSystemTime();
}
void updatePeriodicSystemVariables()
{
    update_g_light_position();
    update_g_camera_distance();
    update_g_view_position();
    update_g_view_matrix();
    update_g_projection_matrix();
}
void initializeSystemVariables()
{
    updateRegularSystemVariables();
    updatePeriodicSystemVariables();
}