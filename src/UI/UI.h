#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <bits/chrono.h>

#include "../Plane/Plane.h"
#include "glm/vec2.hpp"

class PlaneRegistry;
class AirportRegistry;
class Airport;
class Plane;
struct GLFWwindow;

namespace TempoUI
{
    class UIRenderer;
    class Button;
}

enum class State: uint8_t
{
    Normal = 0,
    two_x = 1,
    four_x = 2,
    Paused = 3
};

struct AirportInfo
{
    AirportInfo(const std::string& name, const std::string& region, const std::string& time_zone, glm::dvec2 loc, const std::vector<Plane>& planes);
    const std::string m_name = "";
    const std::string m_region = "";
    const std::string m_time_zone;
    glm::dvec2 m_location = glm::dvec2(0.0);
    const std::vector<Plane>& m_planes;
};

struct SelectedInfo
{
    TempoUI::Button* button = nullptr;
    std::string name = "";
    bool airport = false;
};

struct PlaneInfo
{
    TempoUI::Button* button = nullptr;
    std::string plane_name = "";
    FlightInfo flight_info;
};

class UI
{
public:
    UI(const char* theme_data = nullptr);
    ~UI() = default;

    void init(int width, int height, GLFWwindow* window);
    bool draw(double delta_time);
    void reset_side_panel() const;
    void display_airport_info(AirportInfo info) const;
    void display_plane_info(PlaneInfo info) const;

    void register_airport(const AirportInfo& info);
    void register_plane(const Plane& plane);

    void create_basic_ui();
    void update_clocks(AirportRegistry& airport_registry, const std::chrono::sys_seconds &simulated_utc) const;
    void update_planes(const PlaneRegistry& plane_registry, const std::vector<std::string>& removed_planes);

    TempoUI::UIRenderer& get_ui_renderer() const;

    State get_toggled_state() const;

private:
    std::unique_ptr<TempoUI::UIRenderer> m_ui_renderer;
    bool m_clicked_this_frame = false;

    SelectedInfo selected_info;

    State toggled_state = State::Paused;
    std::unordered_map<std::string, PlaneInfo> m_plane_buttons;
};
