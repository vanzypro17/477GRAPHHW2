#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>

enum C_TYPE {ORTOGONAL , PERSPECTİVE};
enum T_TYPE {TRANSLATION , SCALING , ROTATION};


struct Vec3{

};

struct ImagePlane{

};

struct Vertex{
    int id;
    Vec3 color;
    Vec3 position;
};

struct Camera{
    int id;
    C_TYPE type;
    Vec3 e;
    Vec3 gaze;
    Vec3 up;
    Vec3 u;
    ImagePlane image_plane;
    char* output_name;


};

struct Transformation{

};




struct Scene{
    Camera camera;
    bool culling;
    Vec3 backgroundcolor;
    std::vector<Vertex> vertices;



};



