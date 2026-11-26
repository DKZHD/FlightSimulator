#include "PlaneRegistry.h"

#include <algorithm>

#include "../Plane/Plane.h"
#include "../AirportRegistry/AirportRegistry.h"
#include "../Airport/Airport.h"

std::vector<std::string> PlaneRegistry::update_planes(double delta_time, AirportRegistry& airport_registry)
{
    std::vector<std::string> removed_planes;
    for (auto& element: m_planes)
    {
        // False means it didn't move
        if (!element.update(delta_time))
        {
            FlightInfo flight_info = element.get_current_flight_info();
            Airport* airport = airport_registry.get_airport_by_name(flight_info.target_destination_name.c_str());
            flight_info.target_destination_name.clear();
            element.set_flight_info(flight_info);
            airport->add_plane(element);
            removed_planes.push_back(element.get_plane_name());
        }
    }
    std::erase_if(m_planes, [](const Plane& plane)->bool
    {
        return plane.get_current_flight_info().target_destination_name.empty();
    });
    return removed_planes;
}

void PlaneRegistry::register_departure(Plane &&plane, const FlightInfo &flight_info)
{
    plane.set_flight_info(flight_info);
    m_planes.push_back(std::move(plane));
}

Plane * PlaneRegistry::get_plane(const char *plane_name)
{
    for (auto& element: m_planes)
    {
        if (element.get_plane_name() == plane_name)
        {
            return &element;
        }
    }
    return nullptr;
}

const std::vector<Plane> & PlaneRegistry::get_planes() const
{
    return m_planes;
}

