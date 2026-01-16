#include "../../include/render/face.hpp"
#include "../../include/math/math.hpp"
#include <vector>

std::vector<render::Face> render::Face::triangulate() const {
    std::vector<Face> triangles;
    if (vertices.size() < 3) return triangles;

    triangles.reserve(vertices.size() - 2);

    for (size_t i = 1; i < vertices.size() - 1; i++) {
        std::vector<gmath::Vector3f> triagle = {
            vertices[0], vertices[i], vertices[i+1]
        };
        triangles.emplace_back(triagle);
    }
    
    return triangles;
}

std::vector<gmath::Vector3f>& render::Face::get_vertices() {
    return this->vertices;
}

const std::vector<gmath::Vector3f>& render::Face::get_vertices() const {
    return this->vertices;
}