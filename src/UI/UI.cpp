#include "UI.h"

#include <chrono>
#include <glad/glad.h>
#include <TempoUI/TempoUI.h>

#include "../Airport/Airport.h"
#include "../AirportRegistry/AirportRegistry.h"
#include "../PlaneRegistry/PlaneRegistry.h"

AirportInfo::AirportInfo(const std::string &name, const std::string& region, const std::string& time_zone, glm::dvec2 loc, const std::vector<Plane> &planes)
: m_name(name),m_region(region), m_time_zone(time_zone), m_location(loc), m_planes(planes)
{
}

UI::UI(const char *theme_data)
{
    m_ui_renderer = std::make_unique<TempoUI::UIRenderer>(theme_data);
}

void UI::init(int width, int height, GLFWwindow* window)
{
    m_ui_renderer->init(width, height);
    m_ui_renderer->set_before_draw([]()
    {
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(0.1f,0.4f,0.2f,1.0f);
    });
    TempoUI::UI::GLFW::init_input(window);

    m_ui_renderer->add_image("Plane", "../assets/images/plane.png");
    m_ui_renderer->add_image("Airport", "../assets/images/airport_circular.png");
    m_ui_renderer->add_image("WorldMap", "../assets/images/bluemarble-2048.png");

    m_ui_renderer->add_font(
    "default_font",
    "resources/fonts/seguiemj.ttf",
    24);

    m_ui_renderer->add_element<TempoUI::Image>(TempoUI::ImageConfig().texture_name("WorldMap").size(glm::vec2(1920,1080)));

    const auto outline = m_ui_renderer->add_element<TempoUI::BorderedBox>(TempoUI::BorderedBoxConfig()
    .id("Outline")
    .size(glm::vec2(60.f))
    .outer_color(glm::vec4(0.f))
    .radius(glm::vec4(30.f))
    .inner_color(glm::vec4(0.8f,0.f,0.f,1.f)));
    outline->set_state(TempoUI::ElementState::VISIBLE, false);

    TempoUI::EventManager::get().bind_mouse_button_event([this, outline](TempoUI::UI::MouseButton button, TempoUI::UI::Action action)
    {
        auto SidePanel = m_ui_renderer->get_element<TempoUI::BorderedBox>("SidePanel");
        auto Controls = m_ui_renderer->get_element<TempoUI::HorizontalBox>("Controls");

        if (SidePanel->check_state(TempoUI::VISIBLE) && button == TempoUI::UI::MouseButton::Left && action == TempoUI::UI::Action::Press)
        {
            if (!m_clicked_this_frame && !SidePanel->isHovered() && !Controls->isHovered())
            {
                reset_side_panel();
                if (selected_info.button)
                {
                    outline->set_state(TempoUI::ElementState::VISIBLE, false);
                    selected_info.button = nullptr;
                    selected_info.name = "";
                    selected_info.airport = false;
                }
            }
        }
        else if (button == TempoUI::UI::MouseButton::Left && action == TempoUI::UI::Action::Release)
        {
            m_clicked_this_frame = false;
        }
    });
}

bool UI::draw(double delta_time)
{
    return m_ui_renderer->draw(delta_time);
}

void UI::reset_side_panel() const
{
    auto SidePanel = m_ui_renderer->get_element<TempoUI::BorderedBox>("SidePanel");

    SidePanel->set_state(TempoUI::ElementState::VISIBLE, false);
    SidePanel->get_element<TempoUI::VerticalBox>("VerticalLayout")->get_children().clear();
    SidePanel->mark_dirty();
}

void UI::display_airport_info(AirportInfo info) const
{
    auto SidePanel = m_ui_renderer->get_element<TempoUI::BorderedBox>("SidePanel");
    SidePanel->set_state(TempoUI::ElementState::VISIBLE, true);

    auto vert = SidePanel->get_element<TempoUI::VerticalBox>("VerticalLayout");

    vert->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .align_hori(TempoUI::TextHorizontalAlignment::Left)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .text("🏢 "+info.m_name)
        .position(glm::vec2(20.f,0.f))
        .size(glm::vec2(300,50)));
    vert->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .align_hori(TempoUI::TextHorizontalAlignment::Left)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .text("🌍 "+info.m_region)
        .position(glm::vec2(20.f,0.f))
        .size(glm::vec2(300,50)));

    const auto location_box = vert->create_child<TempoUI::HorizontalBox>(TempoUI::HorizontalBoxConfig()
        .position(glm::vec2(10.f,0.f))
        .size(glm::vec2(300,50)));

    location_box->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .text("🧭")
        .align_hori(TempoUI::TextHorizontalAlignment::Center)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .size(glm::vec2(50.f)));

    char latDir = info.m_location.y >= 0 ? 'N' : 'S';
    char lonDir = info.m_location.x >= 0 ? 'E' : 'W';

    const auto lon_lat_vert = location_box->create_child<TempoUI::VerticalBox>(TempoUI::VerticalBoxConfig()
        .size(glm::vec2(250,50)));

    lon_lat_vert->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .size(glm::vec2(250,25))
        .align_hori(TempoUI::TextHorizontalAlignment::Left)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .text(std::format("{:08.4f}° {}", std::abs(info.m_location.y), latDir)));

    lon_lat_vert->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .size(glm::vec2(250,25))
        .align_hori(TempoUI::TextHorizontalAlignment::Left)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .text(std::format("{:08.4f}° {}", std::abs(info.m_location.x), lonDir)));

    const auto time_box = vert->create_child<TempoUI::HorizontalBox>(TempoUI::HorizontalBoxConfig()
        .position(glm::vec2(20.f,0.f))
        .size(glm::vec2(300,50)));

    time_box->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .id("TimeText")
        .size(glm::vec2(300,50))
        .align_hori(TempoUI::TextHorizontalAlignment::Left)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .text(""));
}

void UI::display_plane_info(PlaneInfo info) const
{
    reset_side_panel();

    auto SidePanel = m_ui_renderer->get_element<TempoUI::BorderedBox>("SidePanel");
    SidePanel->set_state(TempoUI::ElementState::VISIBLE, true);

    auto vert = SidePanel->get_element<TempoUI::VerticalBox>("VerticalLayout");

    vert->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .text(info.plane_name)
        .align_hori(TempoUI::TextHorizontalAlignment::Center)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .size(glm::vec2(300,50)));

    vert->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .text(std::format("✈️ {} → {}", info.flight_info.origin_name, info.flight_info.target_destination_name))
        .position(glm::vec2(20.f,0.f))
        .align_hori(TempoUI::TextHorizontalAlignment::Left)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .size(glm::vec2(300,50)));

    vert->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .id("TimeLeft")
        .position(glm::vec2(20.f,0.f))
        .align_hori(TempoUI::TextHorizontalAlignment::Left)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .size(glm::vec2(300,50)));
}

void UI::register_airport(const AirportInfo& info)
{
    const glm::vec2 screen_pos(((info.m_location.x + 180.0)/360.0)*1920.0, ((90-info.m_location.y)/180.0)*1080.0);
    constexpr glm::vec2 display_size(50.f);

    const auto button = m_ui_renderer->add_element<TempoUI::Button>(TempoUI::ButtonConfig()
    .position(glm::vec2(screen_pos-(display_size/2.f)))
    .size(display_size)
    .radius(glm::vec4(25.f)));

    button->create_child<TempoUI::Image>(TempoUI::ImageConfig()
        .texture_name("Airport")
        .id("_")
        .size(display_size));

    button->set_on_click([button, this, info]()
    {
        m_clicked_this_frame = true;
        reset_side_panel();
        display_airport_info(info);

        const auto outline = m_ui_renderer->get_element<TempoUI::BorderedBox>("Outline");
        outline->set_state(TempoUI::ElementState::VISIBLE, true);
        outline->set_local_position(button->get_position()- ((outline->get_size() - button->get_size())/2.f));

        selected_info.button = button;
        selected_info.name = info.m_name;
        selected_info.airport = true;
    });
}

void UI::register_plane(const Plane &plane)
{
    if (m_plane_buttons.contains(plane.get_plane_name()))
    {
        std::cerr << "Plane already registered" << std::endl;
    }
    glm::dvec2 screen_pos(((plane.get_current_position().x + 180.0)/360.0)*1920.0, ((90-plane.get_current_position().y)/180.0)*1080.0);

    auto button = m_ui_renderer->add_element<TempoUI::Button>(TempoUI::ButtonConfig()
        .id(plane.get_plane_name())
        .position(glm::vec2(screen_pos - 20.0))
        .size(glm::vec2(40.f))
        .color(glm::vec4(1.f,1.f,1.f,0.f))
        .hover_color(glm::vec4(0.f,0.9f,1.f,1.f))
        .clicked_color(glm::vec4(0.f,0.7f,8.f,1.f)));

    button->create_child<TempoUI::Image>(TempoUI::ImageConfig()
        .texture_name("Plane")
        .size(glm::vec2(40.f)));

    m_plane_buttons.emplace(plane.get_plane_name(), PlaneInfo{.button = button, .plane_name = plane.get_plane_name(), .flight_info = plane.get_current_flight_info()});

    button->set_on_click([this, name = plane.get_plane_name()]()
    {
        m_clicked_this_frame = true;
        display_plane_info(m_plane_buttons.at(name));
        selected_info.name = name;
        selected_info.airport = false;
    });

}

void UI::create_basic_ui()
{
    const auto Controls = m_ui_renderer->add_element<TempoUI::HorizontalBox>(TempoUI::HorizontalBoxConfig()
        .position(glm::vec2(10.f,995.f))
        .id("Controls")
        .spacing(5.f)
        .size(glm::vec2(450.f,100.f)));

    const auto resume = Controls->create_child<TempoUI::Button>(TempoUI::ButtonConfig()
        .size(glm::vec2(75.f))
        .id("Resume"));
    resume->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .text("▷")
        .align_hori(TempoUI::TextHorizontalAlignment::Center)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .size(glm::vec2(75.f)));
    resume->set_on_click([this]()
    {
       toggled_state = State::Normal;
    });

    const auto two_times = Controls->create_child<TempoUI::Button>(TempoUI::ButtonConfig()
        .size(glm::vec2(75.f))
        .id("2x"));
    two_times->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .text("2x")
        .align_hori(TempoUI::TextHorizontalAlignment::Center)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .size(glm::vec2(75.f)));
    two_times->set_on_click([this]()
    {
        toggled_state = State::two_x;
    });

    const auto four_times = Controls->create_child<TempoUI::Button>(TempoUI::ButtonConfig()
        .size(glm::vec2(75.f))
        .id("4x"));
    four_times->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .text("4x")
        .align_hori(TempoUI::TextHorizontalAlignment::Center)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .size(glm::vec2(75.f)));
    four_times->set_on_click([this]()
    {
        toggled_state = State::four_x;
    });

    const auto pause = Controls->create_child<TempoUI::Button>(TempoUI::ButtonConfig()
    .size(glm::vec2(75.f))
    .id("Pause"));
    pause->create_child<TempoUI::Text>(TempoUI::TextConfig()
        .text("||")
        .align_hori(TempoUI::TextHorizontalAlignment::Center)
        .align_vert(TempoUI::TextVerticalAlignment::Center)
        .size(glm::vec2(75.f)));
    pause->set_on_click([this]()
    {
       toggled_state = State::Paused;
    });

    const auto SidePanel = m_ui_renderer->add_element<TempoUI::BorderedBox>(TempoUI::BorderedBoxConfig()
        .position(glm::vec2(10,10))
        .size(glm::vec2(300,250))
        .id("SidePanel"));

    SidePanel->set_state(TempoUI::ElementState::VISIBLE, false);

    auto vert = SidePanel->create_child<TempoUI::VerticalBox>(TempoUI::VerticalBoxConfig()
        .id("VerticalLayout")
        .position(glm::vec2(0,5))
        .spacing(10.f));
}

void UI::update_clocks(AirportRegistry& airport_registry, const std::chrono::sys_seconds &simulated_utc) const
{
    if (const auto SidePanel = m_ui_renderer->get_element<TempoUI::BorderedBox>("SidePanel"); SidePanel->check_state(TempoUI::VISIBLE))
    {
        if (selected_info.airport == true)
        {
            Airport* airport = airport_registry.get_airport_by_name(selected_info.name.c_str());
            const auto TimeText = SidePanel->get_element<TempoUI::Text>("TimeText");
            std::chrono::zoned_time<std::chrono::seconds> local_time{airport->get_time_zone(),simulated_utc};

            TimeText->update_text(std::format("🕓 {:%H:%M:%S} ({:%Z})", local_time, local_time));
        }
        else
        {
            const auto TimeLeft = SidePanel->get_element<TempoUI::Text>("TimeLeft");
            if (auto it = m_plane_buttons.find(selected_info.name); it != m_plane_buttons.end())
            {
                TimeLeft->update_text(std::format("⏱️ {:2}h {:02}min",
                    static_cast<int>(it->second.flight_info.time_left / 3600.0), static_cast<int>(it->second.flight_info.time_left / 60.0)%60));
            }
        }
    }
}

void UI::update_planes(const PlaneRegistry &plane_registry, const std::vector<std::string> &removed_planes)
{
    for (const std::string& plane_name : removed_planes)
    {
        if (!selected_info.airport && selected_info.name == plane_name)
        {
            auto SidePanel = m_ui_renderer->get_element<TempoUI::BorderedBox>("SidePanel");
            if (auto* TimeLeft = SidePanel->get_element<TempoUI::Text>("TimeLeft"))
            {
                TimeLeft->update_text("⏱️ Arrived");
            }
        }
        m_ui_renderer->remove_element_from_canvas(plane_name);
        m_plane_buttons.erase(plane_name);
    }
    for (const Plane& plane : plane_registry.get_planes())
    {
        if (auto it = m_plane_buttons.find(plane.get_plane_name()); it != m_plane_buttons.end())
        {
            it->second.flight_info = plane.get_current_flight_info();

            glm::dvec2 screen_pos(((plane.get_current_position().x + 180.0)/360.0)*1920.0, ((90-plane.get_current_position().y)/180.0)*1080.0);
            it->second.button->set_local_position(screen_pos-glm::dvec2(it->second.button->get_size()/2.f));
            it->second.button->mark_dirty();
        }
    }
}

TempoUI::UIRenderer & UI::get_ui_renderer() const
{
    return *m_ui_renderer;
}

State UI::get_toggled_state() const
{
    return toggled_state;
}
