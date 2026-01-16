#include "../../include/core/transform.hpp"
#include "../../include/math/math.hpp"

gmath::Vector3f& core::Transform::get_position() { 
    return this->position;
}

gmath::Vector3f& core::Transform::get_rotation() { 
    return this->rotation;
}

gmath::Vector3f& core::Transform::get_scale() { 
    return this->scale;
}

void core::Transform::translate(const gmath::Vector3f& translate) { 
    this->position += translate;
    this->is_dirty = true;
}

void core::Transform::rotate(const gmath::Vector3f& rotate) { 
    this->rotation += rotate;
    this->is_dirty = true;
}

void core::Transform::resize(const gmath::Vector3f& resize) { 
    this->scale.x *= resize.x;
    this->scale.y *= resize.y;
    this->scale.z *= resize.z;
    this->is_dirty = true;
}

void core::Transform::set_position(const gmath::Vector3f& position) { 
    this->position = position;
    this->is_dirty = true;
}

void core::Transform::set_rotation(const gmath::Vector3f& rotation) { 
    this->rotation = rotation;
    this->is_dirty = true;
}

void core::Transform::set_scale(const gmath::Vector3f& scale) { 
    this->scale = scale;
    this->is_dirty = true;
}

static gmath::Matrix4f create_rotation_matrix(const gmath::Vector3f& angles) {    
    gmath::Matrix4f rx = gmath::Matrix4f::rotation_x(angles.x);
    gmath::Matrix4f ry = gmath::Matrix4f::rotation_y(angles.y);
    gmath::Matrix4f rz = gmath::Matrix4f::rotation_z(angles.z);
    return rx * ry * rz;
}

void core::Transform::update_matrix() const {
    if (!is_dirty) return;
        
    gmath::Matrix4f s = gmath::Matrix4f::scaling(scale);
    gmath::Matrix4f r = create_rotation_matrix(rotation);
    gmath::Matrix4f t = gmath::Matrix4f::translation(position);
        
    transform_matrix = t * r * s;
    
    is_dirty = false;
}

gmath::Matrix4f core::Transform::get_transform_matrix() {
    update_matrix();
    return transform_matrix;
}

const gmath::Matrix4f& core::Transform::get_transform_matrix() const {
    update_matrix();
    return transform_matrix;
}

gmath::Matrix4f core::Transform::get_translation_matrix() const {
    return gmath::Matrix4f::translation(position);
}

gmath::Matrix4f core::Transform::get_rotation_matrix() const {
    return create_rotation_matrix(rotation);
}

gmath::Matrix4f core::Transform::get_scale_matrix() const {
    return gmath::Matrix4f::scaling(scale);
}

