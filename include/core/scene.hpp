#pragma once

#include <vector>
#include <memory>
#include <string>
#include "../core/object.hpp"
#include <algorithm>

namespace core {

    class Scene {
    private:
        std::vector<std::shared_ptr<Object>> objects;
        std::string name;
        
    public:
        Scene(const std::string& name = "Scene") : name(name) {}
            
        std::shared_ptr<Object> create_object(const std::string& name = "Object") {
            auto obj = std::make_shared<Object>(name);
            objects.push_back(obj);
            return obj;
        }
        
        void add_object(std::shared_ptr<Object> obj) {
            objects.push_back(obj);
        }
            
        std::shared_ptr<Object> find_object(const std::string& name) {
            for (auto& obj : objects) {
                if (obj->get_name() == name) {
                    return obj;
                }
            }
            return nullptr;
        }
            
        const std::vector<std::shared_ptr<Object>>& get_objects() const {
            return objects;
        }
            
        void remove_object(const std::string& name) {
            objects.erase(
                std::remove_if(objects.begin(), objects.end(), [&](const std::shared_ptr<Object>& obj) { return obj->get_name() == name; }),
                objects.end()
            );
        }
            
        void clear() {
            objects.clear();
        }
        
        const std::string& get_name() const { return name; }
        void set_name(const std::string& new_name) { name = new_name; }
    };

}