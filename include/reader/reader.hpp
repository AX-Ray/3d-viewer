#pragma once

#include <string>
#include <vector>
#include <memory>
#include "../core/mesh.hpp"

namespace reader {

    /**
     * @class ObjReader
     * @brief Класс для чтения .obj файлов
     */
    class Obj_reader {
    private:
        std::string file_path;
        
    public:
        /**
         * @brief Конструктор ObjReader
         * @param path Путь к .obj файлу
         */
        Obj_reader(const std::string& path);
        
        /**
         * @brief Читает .obj файл и создает меш
         * @return Указатель на созданный меш или nullptr в случае ошибки
         */
        std::shared_ptr<core::Mesh> read();
        
        /**
         * @brief Проверяет, существует ли файл и является ли он .obj
         * @return true если файл можно прочитать
         */
        bool can_read() const;
        
        /**
         * @brief Возвращает путь к файлу
         * @return Путь к файлу
         */
        const std::string& get_file_path() const;
    };

}