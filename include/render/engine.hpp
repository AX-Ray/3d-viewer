#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "../core/object.hpp"

namespace render {

class Engine {
private:
    sf::RenderWindow window;
    sf::Vector2f screen_center;
    float scale;   
    bool parallel_mode;  
    
public:
    Engine(unsigned int width = 800, unsigned int height = 600, const std::string& title = "3D"): window(sf::VideoMode(width, height), title), screen_center(width / 2.0f, height / 2.0f), scale(100.0f) 
    {          
        window.setFramerateLimit(60);
        parallel_mode = true;        
    }
        
    sf::Vector2f project_point(const gmath::Vector3f& point) const {       
        return sf::Vector2f(
            screen_center.x + point.x * scale,
            screen_center.y - point.y * scale
        );
    }    
       
    void draw_object_wireframe(const core::Object& obj, sf::Color color = sf::Color::White) {
        const auto& mesh = obj.get_mesh();
        auto transformed_vertices = obj.get_transformed_vertices();
        
        size_t vertex_index = 0;
        for (const auto& face : mesh.faces) {
            const auto& face_vertices = face.get_vertices();
            size_t face_size = face_vertices.size();
                        
            for (size_t i = 0; i < face_size; i++) {
                size_t next_i = (i + 1) % face_size;
                
                gmath::Vector3f v1 = transformed_vertices[vertex_index + i];
                gmath::Vector3f v2 = transformed_vertices[vertex_index + next_i];
                
                sf::Vector2f p1 = project_point(v1);
                sf::Vector2f p2 = project_point(v2);
                                
                sf::Vertex line[] = {
                    sf::Vertex(p1, color),
                    sf::Vertex(p2, color)
                };
                
                window.draw(line, 2, sf::Lines);
            }
            
            vertex_index += face_size;
        }
    }
        
    void draw_object_vertices(const core::Object& obj, float point_size = 3.0f, sf::Color color = sf::Color::Red) {
        auto transformed_vertices = obj.get_transformed_vertices();
        
        for (const auto& vertex : transformed_vertices) {
            sf::Vector2f pos = project_point(vertex);
            
            sf::CircleShape point(point_size);
            point.setPosition(pos - sf::Vector2f(point_size, point_size));
            point.setFillColor(color);
            
            window.draw(point);
        }
    }
    
    void draw_object_filled(const core::Object& obj, sf::Color color = sf::Color(100, 100, 200, 150)) {        
        core::Mesh temp_mesh = obj.get_mesh();
        temp_mesh.triangulate_mesh();
        
        auto transformed_vertices = obj.get_transformed_vertices();        

        size_t vertex_index = 0;
        for (const auto& face : temp_mesh.faces) {
            const auto& face_vertices = face.get_vertices();
            
            sf::ConvexShape triangle;
                triangle.setPointCount(3);
                triangle.setFillColor(color);
                triangle.setOutlineColor(sf::Color::White);                
                
                for (size_t i = 0; i < 3; i++) {
                    gmath::Vector3f v = transformed_vertices[vertex_index + i];
                    sf::Vector2f pos = project_point(v);
                    triangle.setPoint(i, pos);
                }
                
                window.draw(triangle);
            
            vertex_index += face_vertices.size();
        }
    }               
    
    void render() {
        window.clear(sf::Color::Black);                
        
        window.display();
    }
    
    sf::RenderWindow& get_window() { return window; }
    const sf::Vector2f& get_screen_center() const { return screen_center; }
    float get_scale() const { return scale; }
    void set_scale(float new_scale) { scale = new_scale; }
};

} 