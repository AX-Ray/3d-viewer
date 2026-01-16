#include <iostream>
#include "../include/core/object.hpp"
#include "../include/core/mesh.hpp"
#include "../include/render/face.hpp"

int main() {        
    std::vector<gmath::Vector3f> quad_vertices = {
        gmath::Vector3f(-0.5f, -0.5f, 0),
        gmath::Vector3f(0.5f, -0.5f, 0),
        gmath::Vector3f(0.5f, 0.5f, 0),
        gmath::Vector3f(-0.5f, 0.5f, 0)
    };
    
    render::Face quad(quad_vertices);
    core::Mesh mesh;
    mesh.faces.push_back(quad);
    
    std::cout << "Mesh has " << mesh.get_face_count() << " faces" << std::endl;
    std::cout << "Mesh has " << mesh.get_vertex_count() << " vertices" << std::endl;
        
    core::Object obj("Test");
    obj.set_mesh(mesh);
        
    obj.get_transform().set_position(gmath::Vector3f(2.0f, 0.0f, 0.0f));
    obj.get_transform().rotate(gmath::Vector3f(0, 0.5f, 0)); 
        
    auto transformed = obj.get_transformed_vertices();
    std::cout << "Object has " << transformed.size() << " transformed vertices" << std::endl;
        
    for (size_t i = 0; i < std::min(transformed.size(), size_t(3)); i++) {
        std::cout << "Vertex " << i << ": " << transformed[i] << std::endl;
    }
    
    return 0;
}