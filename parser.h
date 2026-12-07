#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>







struct Int3{
    int a;
    int b;
    int c;

};

struct Vec3{
    float a;
    float b;
    float c;
};

struct ImagePlane{
    float l;
    float r;
    float t;
    float b;
    float n;
    float f;
    int hres; // horizontal resolution 
    int vres; // vertical resolution

};

struct Vertex{
    int id;
    Vec3 color;
    Vec3 position;
};

struct Transformation{
    int id;
    std::string type;
    Vec3 value;
    float angle = 0;
};

struct Triangle{
    Int3 vertices;
    Vec3 normal;
};


struct Mesh{
    int id;
    std::vector<Int3> triangles;
};



struct Camera{
    int id;
    std::string type;
    Vec3 e;
    Vec3 u = {0 , 0, 0};
    Vec3 gaze = {0 , 0, 0};
    Vec3 up = {0 , 0, 0};
    Vec3 w = {0,0,0};
    Vec3 v = {0,0,0};
    ImagePlane image_plane;
    std::string output_name;
    
    
};


struct Instance{
    int id;
    int mesh_id;
    std::string instance_type;
    std::vector<Transformation> transformations;


};


struct Scene{
    std::vector<Camera> cameras;
    bool culling;
    Vec3 backgroundcolor;
    std::vector<Vertex> vertices;
    std::vector<Transformation> translations;
    std::vector<Transformation> scalings;
    std::vector<Transformation> rotations;
    std::vector<Mesh> meshes;
    std::vector<Instance> instances;
};


Scene loadscene(const std::string filename);




#endif