#pragma once
#include <optional>
#include <string>
#include <vector>
#include <glm/vec2.hpp>

#include "../Plane/Plane.h"

using AirportID = int;

class Airport final
{
public:
    Airport(const std::string &airport_name, const std::string& region_name, const std::string& time_zone_name, glm::dvec2 airport_location);
    const std::string &get_airport_name() const;
    const std::string &get_region_name() const;
    const std::string &get_time_zone() const;
    glm::dvec2 get_airport_location() const;
    std::optional<Plane> move_plane();
    void add_plane(const Plane &plane);

    const std::vector<Plane>& get_planes() const;

protected:
    friend class AirportRegistry;
    AirportID m_airport_id = -1;

private:
    const std::string m_airport_name;
    glm::dvec2 m_airport_location = glm::dvec2(0.0, 0.0);
    const std::string m_region_name;
    const std::string m_time_zone_name;
    std::vector<Plane> m_planes;
};

