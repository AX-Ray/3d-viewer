#include <iostream>
#include <memory>
#include <cmath>

#include "../include/render/engine.hpp"
#include "../include/core/scene.hpp"
#include "../include/core/mesh.hpp"
#include "../include/reader/reader.hpp"

int main(int argc, char* argv[]) {
    render::Engine engine(1900, 1000, "3D");
    
    core::Scene scene("scene");
    
    std::shared_ptr<core::Mesh> mesh;
        
    if (argc > 1) {
        std::string obj_path = argv[1];        
        
        reader::Obj_reader reader(obj_path);
        
        if (reader.can_read()) {
            mesh = reader.read();
        } else {
            std::cerr << "Cannot read OBJ file: " << obj_path << std::endl;
            std::cerr << "Using default cube instead." << std::endl;
        }
    }
        
    if (!mesh) {
        std::cout << "Creating default cube..." << std::endl;
        mesh = std::make_shared<core::Mesh>(core::Mesh::create_cube(1.0f));
    }
    
    auto obj = scene.create_object("Object");
    obj->set_mesh(*mesh);
    obj->get_transform().set_position(gmath::Vector3f(0, 0, 0));
    
    auto& window = engine.get_window();
    sf::Clock clock;
    
    while (window.isOpen()) {
        float delta_time = clock.restart().asSeconds();
        
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            
            if (event.type == sf::Event::KeyPressed) {
                switch (event.key.code) {
                    case sf::Keyboard::Escape:
                        window.close();
                        break;
                    case sf::Keyboard::Space:
                        break;
                    case sf::Keyboard::Up:
                        engine.set_scale(engine.get_scale() * 1.1f);
                        break;
                    case sf::Keyboard::Down:
                        engine.set_scale(engine.get_scale() / 1.1f);
                        break;
                }
            }
        }
        
        static float rotation_angle = 0.0f;
        rotation_angle += delta_time * 0.5f;
        
        obj->get_transform().set_rotation(gmath::Vector3f(rotation_angle * 0.3f, rotation_angle, rotation_angle * 0.2f));
        
        window.clear(sf::Color(30, 30, 50));
                
        core::Object temp_obj = *obj;
        temp_obj.get_mesh().triangulate_mesh();
        engine.draw_object_filled(temp_obj, sf::Color(100, 150, 200, 150));
        engine.draw_object_wireframe(temp_obj);
        
        static int frame_count = 0;
        static float time_accumulator = 0.0f;
        time_accumulator += delta_time;
        frame_count++;
        
        if (time_accumulator >= 1.0f) {
            std::cout << "FPS: " << frame_count << std::endl;
            frame_count = 0;
            time_accumulator = 0.0f;
        }
        
        window.display();
    }
    
    return 0;
}