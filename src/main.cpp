#include <chrono>
#include <iostream>
#include "AirportRegistry/AirportRegistry.h"
#include "UI/UI.h"
#include <glad/glad.h>
#include <TempoUI/TempoUI.h>
#include <TempoUI/FileReader/FileReader.h>

#include "Geometry/Geometry.h"
#include "PlaneRegistry/PlaneRegistry.h"

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    GLFWwindow* window = glfwCreateWindow(1920,1080,"FlightSimulator",nullptr,nullptr);
    if (window == nullptr)
    {
        std::cout << "Window creation failed..." << std::endl;
        return -1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cout << "Failed to initialize GLAD." << std::endl;
        glfwTerminate();
        return -1;
    }
    glViewport(0,0,1920,1080);

    UI ui(TempoUI::FileReader::read_File("resources/themes/theme.json").c_str());
    ui.init(1920,1080, window);

    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0.1f,0.4f,0.2f,1.0f);
    glfwSwapBuffers(window);

    AirportRegistry airport_registry;
    PlaneRegistry plane_registry;

    airport_registry.load_airports("../assets/countries/countries.yaml");

    Airport* airport = airport_registry.get_airport_by_name("Oslo");
    airport->add_plane(Plane("Norwegian Airlines"));

    for (const Airport& airport : airport_registry.get_airports())
    {
        ui.register_airport(AirportInfo(airport.get_airport_name(),airport.get_region_name(), airport.get_time_zone(),airport.get_airport_location(), airport.get_planes()));
    }

    double last_frame = glfwGetTime();
    double delta_time = 0.0;

    const std::chrono::system_clock::time_point start_utc = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    std::chrono::duration<double> total_simulated_time{0.0};
    double simulation_speed = 1.0;

    ui.create_basic_ui();

    plane_registry.register_departure(airport->move_plane().value(), FlightInfo{"Oslo", "Sydney",
        airport_registry.get_airport_location_by_name("Sydney"),
        Geometry::travel_time_seconds(airport->get_airport_location(), airport_registry.get_airport_location_by_name("Sydney"),900)});

    ui.register_plane(*plane_registry.get_plane("Norwegian Airlines"));

    while (!glfwWindowShouldClose(window))
    {
        const double current_frame = glfwGetTime();
        delta_time = current_frame - last_frame;
        last_frame = current_frame;


        switch (ui.get_toggled_state())
        {
            case State::Normal:
                simulation_speed = 1.0;
                break;
            case State::two_x:
                simulation_speed = 2.0;
                break;
            case State::four_x:
                simulation_speed = 4.0;
                break;
            case State::Paused:
                simulation_speed = 0.0;
                break;
        }

        const double simulated_delta = delta_time * 300.0 * simulation_speed;

        if (ui.get_toggled_state() != State::Paused)
        {
            total_simulated_time += std::chrono::duration<double>(simulated_delta);
            std::vector<std::string> removed = plane_registry.update_planes(simulated_delta, airport_registry);
            ui.update_planes(plane_registry, removed);

        }
        std::chrono::sys_seconds simulated_utc = std::chrono::floor<std::chrono::seconds>(start_utc+total_simulated_time);
        ui.update_clocks(airport_registry, simulated_utc);

        if (ui.draw(delta_time))
        {
            glfwSwapBuffers(window);
            glfwPollEvents();
        }
        else
        {
            glfwWaitEventsTimeout(1/60.f);
        }
    }
    return 0;
}
