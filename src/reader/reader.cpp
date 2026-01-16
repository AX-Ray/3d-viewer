#include "../../include/reader/reader.hpp"
#include "../../include/math/math.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

namespace reader {

    Obj_reader::Obj_reader(const std::string& path) : file_path(path) {}

    const std::string& Obj_reader::get_file_path() const {
        return file_path;
    }

    bool Obj_reader::can_read() const {
        if (file_path.empty()) {
            return false;
        }
                
        size_t dot_pos = file_path.find_last_of(".");
        if (dot_pos == std::string::npos) {
            return false;
        }
        
        std::string extension = file_path.substr(dot_pos);
        std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);
        
        if (extension != ".obj") {
            return false;
        }
                
        std::ifstream file(file_path);
        return file.good();
    }

    std::shared_ptr<core::Mesh> Obj_reader::read() {
        if (!can_read()) {
            std::cerr << "Cannot read file: " << file_path << std::endl;
            return nullptr;
        }
        
        std::ifstream file(file_path);
        if (!file.is_open()) {
            std::cerr << "Failed to open file: " << file_path << std::endl;
            return nullptr;
        }
        
        auto mesh = std::make_shared<core::Mesh>();
        std::vector<gmath::Vector3f> vertices;
        std::string line;
        
        std::cout << "Reading OBJ file: " << file_path << std::endl;
        
        while (std::getline(file, line)) {            
            if (line.empty() || line[0] == '#') {
                continue;
            }
            
            std::istringstream iss(line);
            std::string prefix;
            iss >> prefix;
            
            if (prefix == "v") { 
                float x, y, z;
                if (iss >> x >> y >> z) {
                    vertices.push_back(gmath::Vector3f(x, y, z));
                }
            }
            else if (prefix == "f") { 
                std::vector<gmath::Vector3f> face_vertices;
                std::string vertex_str;
                
                while (iss >> vertex_str) {                    
                    size_t slash_pos = vertex_str.find('/');
                    if (slash_pos != std::string::npos) {
                        vertex_str = vertex_str.substr(0, slash_pos);
                    }
                    
                    try {                        
                        int vertex_index = std::stoi(vertex_str) - 1;
                        
                        if (vertex_index >= 0 && vertex_index < static_cast<int>(vertices.size())) {
                            face_vertices.push_back(vertices[vertex_index]);
                        } else {
                            std::cerr << "Invalid vertex index: " << vertex_index + 1 
                                      << " (total vertices: " << vertices.size() << ")" << std::endl;
                        }
                    }
                    catch (const std::invalid_argument& e) {
                        std::cerr << "Failed to parse vertex index: " << vertex_str << std::endl;
                        continue;
                    }
                }
                
                if (face_vertices.size() >= 3) {                    
                    render::Face face(face_vertices);
                    mesh->faces.push_back(face);
                }
            }            
        }
        
        file.close();
                
        std::cout << "Vertices: " << vertices.size() << std::endl;
        std::cout << "Faces: " << mesh->get_face_count() << std::endl;
        std::cout << "Total vertices in mesh: " << mesh->get_vertex_count() << std::endl;
        
        return mesh;
    }

}