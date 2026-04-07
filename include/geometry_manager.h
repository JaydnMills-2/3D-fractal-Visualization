#ifndef GEOMETRY_MANAGER_H_
#define GEOMETRY_MANAGER_H_

#include "geometry.h"

class GeometryManager {
public:
    void CreateSphere(std::string name);
    void CreateQuad(std::string name); // New Full-screen plane
    Geometry* GetGeometry(std::string name);

private:
    std::vector<Geometry*> geometryList_;
};

#endif