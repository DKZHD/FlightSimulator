#include "Geometry.h"

#include <algorithm>
#include <cmath>
#include <numbers>

double Geometry::travel_time_seconds(glm::dvec2 from, glm::dvec2 to, double speed)
{
    double radians = std::numbers::pi / 180.0;
    double earth_radius = 6371.0;

    double lat = from.y * radians;
    double lat2 = to.y * radians;
    const double dlat = (to.y - from.y) * radians;
    const double dlon = (to.x - from.x) * radians;

    double sin_lat = std::sin(dlat/2.0);
    double sin_lon = std::sin(dlon/2.0);

    double a = sin_lat * sin_lat + std::cos(lat) * std::cos(lat2) * sin_lon * sin_lon;
    double distance = 2.0 * earth_radius * std::asin(std::sqrt(std::clamp(a,0.0,1.0)));

    return distance / speed * 3600.0;
}
