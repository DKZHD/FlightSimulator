#include "AirportRegistry.h"

#include <fstream>
#include <iostream>

AirportID AirportRegistry::add_airport(Airport airport)
{
    airport.m_airport_id = m_airport_registry.size();
    m_airport_registry.emplace_back(airport);
    return airport.m_airport_id;
}

AirportID AirportRegistry::get_airport_id_by_name(const char *airport_name)
{
    const auto airport_it = std::ranges::find_if(
    m_airport_registry, [airport_name](const Airport &airport)-> bool
    {
        return airport.m_airport_name == airport_name;
    });
    if (airport_it != m_airport_registry.end())
    {
        return airport_it->m_airport_id;
    }
    std::cerr << "Couldn't find airport id for: " << airport_name << std::endl;
    return -1;
}

glm::vec2 AirportRegistry::get_airport_location(AirportID airport_id) const
{
    // Aligned in the current example so m_airport_registry[airport_id] would work with a O(1) guaranteed.
    // Future proofed in this way in case of later reordering.

    const auto airport_it = std::ranges::find_if(
        m_airport_registry, [airport_id](const Airport &airport)-> bool
        {
            return airport.m_airport_id == airport_id;
        });

    if (airport_it != m_airport_registry.end())
    {
        return airport_it->get_airport_location();
    }

    std::cerr << "Couldn't find airport with ID: " << airport_id << std::endl;
    return glm::vec2(0.0f, 0.0f);
}

glm::vec2 AirportRegistry::get_airport_location_by_name(const char *airport_name) const
{
    const auto airport_it = std::ranges::find_if(
        m_airport_registry, [airport_name](const Airport &airport)-> bool
        {
            return airport.get_airport_name() == airport_name;
        });

    if (airport_it != m_airport_registry.end())
    {
        return airport_it->get_airport_location();
    }

    std::cerr << "Couldn't find airport with Name: " << airport_name << std::endl;
    return glm::vec2(0.0f, 0.0f);
}

Airport *AirportRegistry::get_airport(AirportID airport_id)
{
    for (Airport& airport : m_airport_registry)
    {
        if (airport.m_airport_id == airport_id)
        {
            return &airport;
        }
    }

    std::cerr << "Couldn't find airport with ID: " << airport_id << std::endl;
    return nullptr;
}

Airport *AirportRegistry::get_airport_by_name(const char *airport_name)
{
    for (Airport& airport : m_airport_registry)
    {
        if (airport.m_airport_name == airport_name)
        {
            return &airport;
        }
    }

    std::cerr << "Couldn't find airport with Name: " << airport_name << std::endl;
    return nullptr;
}

const std::vector<Airport> & AirportRegistry::get_airports()
{
    return m_airport_registry;
}

void AirportRegistry::load_airports(const char *filename)
{
    std::ifstream ifs(filename);
    if (!ifs.is_open())
    {
        std::cerr << "Couldn't open file " << filename << std::endl;
        return;
    }
    while (!ifs.eof())
    {
        std::string name;
        std::getline(ifs, name);
        if (name.length() == 0)
            continue;
        name = name.substr(6);

        std::string region;
        std::getline(ifs, region);
        region = region.substr(8);

        std::string time_zone;
        std::getline(ifs, time_zone);
        time_zone = time_zone.substr(11);

        std::string longitude;
        std::getline(ifs, longitude);
        longitude = longitude.substr(11);

        std::string latitude;
        std::getline(ifs, latitude);
        latitude = latitude.substr(10);

        add_airport({name, region, time_zone, glm::dvec2(std::stod(longitude), std::stod(latitude))});
    }
}
