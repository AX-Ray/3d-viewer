#include "../../include/core/mesh.hpp"
#include "../../include/render/face.hpp"

void core::Mesh::triangulate_mesh() {
    std::vector<render::Face> faces_tri;
    for(const render::Face& face : this->faces) {
        std::vector<render::Face> triangles = face.triangulate();
        faces_tri.insert(faces_tri.end(), triangles.begin(), triangles.end());
    }
    this->faces = std::move(faces_tri);
}

std::vector<gmath::Vector3f> core::Mesh::get_all_vertices() const {
    std::vector<gmath::Vector3f> vertices;
    
    for (const auto& face : faces) {
        const auto& face_vertices = face.get_vertices();
        vertices.insert(vertices.end(), face_vertices.begin(), face_vertices.end());
    }
    
    return vertices;
}

size_t core::Mesh::get_vertex_count() const {
    size_t count = 0;
    for (const auto& face : faces) {
        count += face.get_vertices().size();
    }
    return count;
}

size_t core::Mesh::get_face_count() const {
    return faces.size();
}


core::Mesh core::Mesh::create_cube(float size) {
    Mesh mesh;
    
    float half = size / 2.0f;
        
    std::vector<gmath::Vector3f> vertices = {    
        gmath::Vector3f(-half, -half,  half),
        gmath::Vector3f( half, -half,  half), 
        gmath::Vector3f( half,  half,  half), 
        gmath::Vector3f(-half,  half,  half), 
                
        gmath::Vector3f(-half, -half, -half), 
        gmath::Vector3f( half, -half, -half), 
        gmath::Vector3f( half,  half, -half), 
        gmath::Vector3f(-half,  half, -half)  
    };
       
    std::vector<std::vector<gmath::Vector3f>> face_vertices = {        
        {vertices[0], vertices[1], vertices[2], vertices[3]},        
        {vertices[1], vertices[5], vertices[6], vertices[2]},
        {vertices[5], vertices[4], vertices[7], vertices[6]},        
        {vertices[4], vertices[0], vertices[3], vertices[7]},        
        {vertices[3], vertices[2], vertices[6], vertices[7]},        
        {vertices[0], vertices[4], vertices[5], vertices[1]}
    };
        
    for (const auto& face_verts : face_vertices) {
        mesh.faces.push_back(render::Face(face_verts));
    }
    
    return mesh;
}

core::Mesh core::Mesh::create_quad(float size) {
    Mesh mesh;
    
    float half = size / 2.0f;
    
    std::vector<gmath::Vector3f> vertices = {
        gmath::Vector3f(-half, -half, 0),
        gmath::Vector3f( half, -half, 0),
        gmath::Vector3f( half,  half, 0),
        gmath::Vector3f(-half,  half, 0)
    };
    
    mesh.faces.push_back(render::Face(vertices));
    return mesh;
}

core::Mesh core::Mesh::create_triangle(float size) {
    Mesh mesh;
    
    float half = size / 2.0f;
    
    std::vector<gmath::Vector3f> vertices = {
        gmath::Vector3f(-half, -half, 0),
        gmath::Vector3f( half, -half, 0),
        gmath::Vector3f( 0,     half, 0)
    };
    
    mesh.faces.push_back(render::Face(vertices));
    return mesh;
}