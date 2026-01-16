#pragma once

#include "../math/math.hpp"
namespace core {

    class Transform {
        private:
            gmath::Vector3f position;
            gmath::Vector3f rotation;
            gmath::Vector3f scale;

            mutable gmath::Matrix4f transform_matrix;
            mutable bool is_dirty;

        public:            
            Transform() : position(0, 0, 0), rotation(0, 0, 0), scale(1, 1, 1), is_dirty(true) {}

            gmath::Vector3f& get_position();
            const gmath::Vector3f& get_position() const { 
                return position; 
            }

            gmath::Vector3f& get_rotation();
            const gmath::Vector3f& get_rotation() const { 
                return rotation; 
            }

            gmath::Vector3f& get_scale();
            const gmath::Vector3f& get_scale() const { 
                return scale; 
            } 

            void translate(const gmath::Vector3f& translate);
            void rotate(const gmath::Vector3f& rotation);
            void resize(const gmath::Vector3f& resize);

            void set_position(const gmath::Vector3f& position);
            void set_rotation(const gmath::Vector3f& rotation);
            void set_scale(const gmath::Vector3f& scale);
            
            gmath::Matrix4f get_translation_matrix() const;
            gmath::Matrix4f get_rotation_matrix() const;
            gmath::Matrix4f get_scale_matrix() const;
                        
            gmath::Matrix4f get_transform_matrix();
            const gmath::Matrix4f& get_transform_matrix() const;
            
            void update_matrix() const;
    };

}