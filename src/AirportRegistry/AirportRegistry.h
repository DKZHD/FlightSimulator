#pragma once
#include <vector>
#include "../Airport/Airport.h"


class AirportRegistry
{
public:
    AirportRegistry() = default;
    ~AirportRegistry() = default;

    AirportID add_airport(Airport airport);
    AirportID get_airport_id_by_name(const char* airport_name);

    glm::vec2 get_airport_location(AirportID airport_id) const;
    glm::vec2 get_airport_location_by_name(const char* airport_name) const;

    Airport *get_airport(AirportID airport_id);

    Airport *get_airport_by_name(const char *airport_name);


    const std::vector<Airport>& get_airports();

    void load_airports(const char* filename);

private:
    std::vector<Airport> m_airport_registry;
};
