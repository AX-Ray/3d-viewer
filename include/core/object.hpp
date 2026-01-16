#pragma once

#include "../core/transform.hpp"
#include "../core/mesh.hpp"
#include "../math/math.hpp"
#include <thread>

namespace core {
    
    class Object {
    private:
        Transform transform;
        Mesh mesh;
        std::string name;
        unsigned int threads_count;
        
    public:
        Object(const std::string& name = "Object"): name(name) {
            threads_count = std::thread::hardware_concurrency() - 2;  
        }
                
        Transform& get_transform() { 
            return transform; 
        }        

        const Transform& get_transform() const { 
            return transform; 
        }
                
        Mesh& get_mesh() { 
            return mesh; 
        }     
        
        const Mesh& get_mesh() const {  
            return mesh; 
        }
        
        void set_mesh(const Mesh& new_mesh) { 
            mesh = new_mesh; 
        }
                
        const std::string& get_name() const { 
            return name; 
        }
        void set_name(const std::string& new_name) { 
            name = new_name; 
        }
                
        std::vector<gmath::Vector3f> get_transformed_vertices() const;   
        
        void gtv_threads(std::vector<gmath::Vector3f>& transformed_vertices, const gmath::Matrix4f& transform_matrix, size_t start, size_t end) const;
    };
}