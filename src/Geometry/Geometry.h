#pragma once
#include "glm/vec2.hpp"

class Geometry
{
public:
    Geometry() = default;
    ~Geometry() = default;

    static double travel_time_seconds(glm::dvec2 from, glm::dvec2 to, double speed);

private:
};
