#include "Airport.h"

Airport::Airport(const std::string &airport_name, const std::string &region_name, const std::string &time_zone_name,glm::dvec2 airport_location)
:   m_airport_name(airport_name), m_airport_location(airport_location), m_region_name(region_name), m_time_zone_name(time_zone_name)
{
}

const std::string & Airport::get_airport_name() const
{
    return m_airport_name;
}

const std::string & Airport::get_region_name() const
{
    return m_region_name;
}

const std::string & Airport::get_time_zone() const
{
    return m_time_zone_name;
}

glm::dvec2 Airport::get_airport_location() const
{
    return m_airport_location;
}

std::optional<Plane> Airport::move_plane()
{
    if (m_planes.empty())
    {
        return std::nullopt;
    }

    Plane plane = std::move(m_planes.back());
    plane.set_current_position(m_airport_location);
    m_planes.pop_back();
    return plane;
}

const std::vector<Plane> & Airport::get_planes() const
{
    return m_planes;
}

void Airport::add_plane(const Plane &plane)
{
    m_planes.push_back(plane);
}
