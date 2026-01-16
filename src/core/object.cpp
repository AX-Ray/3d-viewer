#include "../../include/core/object.hpp"
#include "../../include/math/math.hpp"
#include "../../include/render/face.hpp"
#include <vector>
#include <thread>

namespace core {
        
    void Object::gtv_threads(std::vector<gmath::Vector3f>& transformed_vertices, const gmath::Matrix4f& transform_matrix, size_t start, size_t end) const {
        size_t vertex_index = 0;
                
        for (size_t i = 0; i < start; ++i) {
            vertex_index += mesh.faces[i].get_vertices().size();
        }
        
        for (size_t i = start; i < end && i < mesh.faces.size(); ++i) {
            const auto& face = mesh.faces[i];
            const auto& vertices = face.get_vertices();
            
            for (const auto& vertex : vertices) {
                gmath::Vector4f homogenous_vertex(vertex.x, vertex.y, vertex.z, 1.0f);
                gmath::Vector4f transformed = transform_matrix * homogenous_vertex;
                
                transformed_vertices[vertex_index] = gmath::Vector3f(transformed.x, transformed.y, transformed.z);
                vertex_index++;
            }
        }
    }
    
    std::vector<gmath::Vector3f> Object::get_transformed_vertices() const {
        const size_t total_vertices = mesh.get_vertex_count();
        const size_t total_faces = mesh.faces.size();
                
        std::vector<gmath::Vector3f> transformed_vertices(total_vertices);
        const gmath::Matrix4f transform_matrix = transform.get_transform_matrix();
        
        std::vector<std::thread> threads;
            
        size_t faces_per_thread = total_faces / threads_count;
        size_t remainder = total_faces % threads_count;
        
        for (unsigned int i = 0; i < threads_count; ++i) {
            size_t start_face = i * faces_per_thread;
            size_t end_face = start_face + faces_per_thread;
                        
            if (i == threads_count - 1) {
                end_face += remainder;
            }
                            
            threads.emplace_back(&Object::gtv_threads, this, std::ref(transformed_vertices), std::cref(transform_matrix), start_face, end_face);
        }
                    
        for (auto& thread : threads) {
            if (thread.joinable()) {
                thread.join();
            }
        }
        
        return transformed_vertices;
    }
}