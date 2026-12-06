#include "parser.h"
#include "json.hpp"
#include "vec3.h"
#include <cstdlib>    // exit için
#include <fstream>    // dosya açmak için
#include <iostream>   // cout, cerr için
#include <sstream>    // string'in içinden sayı okumak için
using namespace std;

using json = nlohmann::json;

Int3 jsontotriangle(const json& jsontriangle){
    Int3 temp;
    temp.a = jsontriangle[0];
    temp.b = jsontriangle[1];
    temp.c = jsontriangle[2];
    return temp;
}

Vertex jsontovertex(const json& jsonvertex){
    Vertex vertex;
    vertex.id = int(jsonvertex["id"]);
    vertex.color.a = int(jsonvertex["color"][0]); 
    vertex.color.b = int(jsonvertex["color"][1]); 
    vertex.color.c = int(jsonvertex["color"][2]); 

    vertex.position.a = jsonvertex["position"][0];
    vertex.position.b = jsonvertex["position"][1];
    vertex.position.c = jsonvertex["position"][2];

    return vertex;
    

}
Camera jsontocamera(const json& jsoncamera){
    Camera camera;
    camera.id = int(jsoncamera["id"]);
    camera.type = jsoncamera["type"];
    camera.e.a = jsoncamera["position"][0];
    camera.e.b = jsoncamera["position"][1];
    camera.e.c = jsoncamera["position"][2];

    camera.gaze.a = jsoncamera["gaze"][0];
    camera.gaze.b = jsoncamera["gaze"][1];
    camera.gaze.c = jsoncamera["gaze"][2];

    camera.up.a = jsoncamera["up"][0];
    camera.up.b = jsoncamera["up"][1];
    camera.up.c = jsoncamera["up"][2];

    camera.image_plane.l = jsoncamera["imagePlane"]["left"];
    camera.image_plane.r = jsoncamera["imagePlane"]["right"];
    camera.image_plane.t = jsoncamera["imagePlane"]["top"];
    camera.image_plane.b = jsoncamera["imagePlane"]["bottom"];
    camera.image_plane.n = jsoncamera["imagePlane"]["near"];
    camera.image_plane.f = jsoncamera["imagePlane"]["far"];
    camera.image_plane.hres = int(jsoncamera["imagePlane"]["horRes"]);
    camera.image_plane.vres = int(jsoncamera["imagePlane"]["verRes"]);


    camera.output_name = jsoncamera["outputName"];

    return camera;
    
}

Scene loadscene(const std::string filename){
    Scene scene;
    std::ifstream f(filename);
    json data = json::parse(f);


    scene.backgroundcolor.a = int(data["backgroundColor"][0]);
    scene.backgroundcolor.b = int(data["backgroundColor"][1]);
    scene.backgroundcolor.c = int(data["backgroundColor"][2]);

    scene.culling = data["culling_enabled"].get<bool>();


    for(uint16_t i = 0 ; i < data["cameras"].size() ; i++){
        scene.cameras.push_back(jsontocamera(data["cameras"][i]));
    }

    for(uint64_t i = 0; i < data["vertices"].size() ; i++){
        scene.vertices.push_back(jsontovertex(data["vertices"][i]));
    }

    for(uint16_t i = 0 ; i < data["translations"].size() ; i++){
        Transformation t;
        t.angle = 0;
        t.type = "translation";
        t.id = data["translations"][i]["id"];
        t.value.a = data["translations"][i]["value"][0];
        t.value.b= data["translations"][i]["value"][1];
        t.value.c = data["translations"][i]["value"][2];

        scene.translations.push_back(t);

    }

    for(uint16_t i = 0 ; i < data["scalings"].size() ; i++){
        Transformation t;
        t.angle = 0;
        t.type = "scaling";
        t.id = data["scalings"][i]["id"];
        t.value.a = data["scalings"][i]["value"][0];
        t.value.b= data["scalings"][i]["value"][1];
        t.value.c = data["scalings"][i]["value"][2];

        scene.scalings.push_back(t);

    }

    for(uint16_t i = 0 ; i < data["rotations"].size() ; i++){
        Transformation t;
        t.angle = float(data["rotations"][i]["angle"]);
        t.type = "rotation";
        t.id = data["rotations"][i]["id"];
        t.value.a = data["rotations"][i]["axis"][0];
        t.value.b= data["rotations"][i]["axis"][1];
        t.value.c = data["rotations"][i]["axis"][2];

        scene.rotations.push_back(t);

    }

    for(uint64_t i = 0 ; i < data["meshes"].size();i++){
        Mesh mesh;
        const auto& mesh1 = data["meshes"][i];
        mesh.id = mesh1["id"];
        for(uint64_t j = 0  ; j < mesh1["triangles"].size();j++){
            mesh.triangles.push_back(jsontotriangle(mesh1["triangles"][j]));

        }
        scene.meshes.push_back(mesh);
    }

    for(uint64_t i = 0 ; i < data["instances"].size() ; i++){
        const auto& temp = data["instances"][i];
        Instance instance;
        instance.id = temp["id"];
        instance.instance_type = temp["type"];
        instance.mesh_id = temp["meshId"];
        const auto& temp2 = temp["transformations"];
        for(uint64_t j = 0 ; j < temp2.size() ; j++ ){
            if(temp2[j]["type"] == "translation"){
                int tempid = int(temp2[j]["id"]);
                Transformation t = scene.translations[tempid-1];
                instance.transformations.push_back(t);
            }
            
            if(temp2[j]["type"] == "scaling"){
                int tempid = int(temp2[j]["id"]);
                Transformation t = scene.scalings[tempid-1];
                instance.transformations.push_back(t);                
            }

            if(temp2[j]["type"] == "rotation"){
                int tempid = int(temp2[j]["id"]);
                Transformation t = scene.rotations[tempid-1];
                instance.transformations.push_back(t);                
            }
    

        }

        scene.instances.push_back(instance);

       
    }





    return scene;

    
}