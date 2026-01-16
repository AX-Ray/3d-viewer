#pragma once

#include <vector>
#include <string>
#include "../math/math.hpp"
#include "../render/face.hpp"

namespace core {
    class Mesh {
        public:
            std::vector<render::Face> faces;
            
            void triangulate_mesh();

            std::vector<gmath::Vector3f> get_all_vertices() const;
            size_t get_vertex_count() const;
            size_t get_face_count() const;

            static Mesh create_cube(float size = 1.0f);
            static Mesh create_quad(float size = 1.0f);
            static Mesh create_triangle(float size = 1.0f);
    };
}

