#pragma once
#include <string>
#include <vector>

struct FlightInfo;
class AirportRegistry;
class Plane;

class PlaneRegistry
{
public:
    PlaneRegistry() = default;
    ~PlaneRegistry() = default;

    std::vector<std::string> update_planes(double delta_time, AirportRegistry& airport_registry);
    void register_departure(Plane&& plane, const FlightInfo& flight_info);
    Plane* get_plane(const char* plane_name);

    const std::vector<Plane>& get_planes() const;

private:
    std::vector<Plane> m_planes;
};
