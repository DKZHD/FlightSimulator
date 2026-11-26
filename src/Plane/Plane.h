#pragma once
#include <string>
#include <glm/vec2.hpp>

struct FlightInfo
{
    /*
     * -1: Represents unknown location or unset. Also represents idle state like at airport.
     * *0< Represents airport ID.
     */
    std::string origin_name;
    std::string target_destination_name;
    glm::dvec2 current_destination = glm::dvec2(0.0);
    double time_left = -1.0;
};

class Plane
{
public:
    Plane(const std::string &plane_name);

    bool update(double delta_time);
    void set_flight_info(const FlightInfo &info);
    const std::string & get_plane_name() const;
    const FlightInfo & get_current_flight_info() const;
    const glm::dvec2 & get_current_position() const;
    void set_current_position(const glm::dvec2 &position);

private:
    std::string m_plane_name;
    /*
        Based on Numbers found online, both represented in km/h.
        Reference plane: Boeing 747.
        Acceleration is based on average acceleration during takeoff not mathematical calculations.
    */
    int m_acceleration = 8;
    int m_max_speed = 900;
    int m_current_speed = 0;
    glm::dvec2 m_current_position = glm::dvec2(0.0);

    FlightInfo m_current_flight;
};