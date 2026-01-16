#pragma once

#include <vector>
#include "../math/math.hpp"

namespace render {
    class Face {
        private:
            std::vector<gmath::Vector3f> vertices;

        public:
            Face(const std::vector<gmath::Vector3f>& vertices) : vertices(vertices) {}

            std::vector<Face> triangulate() const;  
            
            std::vector<gmath::Vector3f>& get_vertices();
            const std::vector<gmath::Vector3f>& get_vertices() const;
    };
}