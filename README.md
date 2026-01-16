g++ -o app main.cpp core/transform.cpp render/face.cpp core/mesh.cpp core/object.cpp reader/reader.cpp -std=c++23 -lsfml-graphics -lsfml-window -lsfml-system -O3


./app ../resources/models/
