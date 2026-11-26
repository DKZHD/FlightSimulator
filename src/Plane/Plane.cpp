#include "Plane.h"

Plane::Plane(const std::string &plane_name) : m_plane_name(plane_name)
{
}

bool Plane::update(double delta_time)
{
    if (m_current_flight.target_destination_name.empty())
        return false;
    if (m_current_flight.time_left <= 0.0)
    {
        return false;
    }

    const double time_step = std::min(delta_time, m_current_flight.time_left);

    m_current_position +=
    (m_current_flight.current_destination - m_current_position) * time_step / m_current_flight.time_left;
    m_current_flight.time_left -= time_step;
    return true;
}

void Plane::set_flight_info(const FlightInfo &info)
{
    m_current_flight = info;
}

const std::string & Plane::get_plane_name() const
{
    return m_plane_name;
}

const FlightInfo & Plane::get_current_flight_info() const
{
    return m_current_flight;
}

const glm::dvec2 & Plane::get_current_position() const
{
    return m_current_position;
}

void Plane::set_current_position(const glm::dvec2 &position)
{
    m_current_position = position;
}
