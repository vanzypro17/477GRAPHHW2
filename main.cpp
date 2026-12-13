#include <stdio.h>
#include <iostream>
#include "parser.h"
#include "vec3.h"
#include "ppm.h"
#include <cmath>
#include <algorithm>


const float PI = 3.14159265358979f;
struct ScreenVertex{
    float x,y,z;
    Vec3 color;
};
struct Matris{
    float m[4][4];
};

struct Vec4{
    float m[4];
};

Matris matrisproduct(const Matris& a , const Matris& b){
    Matris result;

    for(int i= 0; i < 4 ; i++){
        for(int j = 0 ; j < 4 ; j++){
            result.m[i][j] = 0;
        }
    }

    for(int i = 0 ; i < 4 ; i++){
        for(int j= 0; j < 4 ; j++){
            for(int k = 0 ; k < 4 ; k++){

                result.m[i][k] += a.m[i][j] * b.m[j][k];  
            }


        }
    }

    return result;

}

Vec4 matriscarpipoint(const Matris& matris , const Vec4& point){
    Vec4 sonuc;

    for(int i = 0; i < 4 ; i++){
        sonuc.m[i] =  0;

    }

    for(int i = 0 ; i < 4 ; i++){
        for(int j = 0 ; j < 4 ; j++){
            sonuc.m[i] += matris.m[i][j] * point.m[j];
        }
    }

    return sonuc;

}
void make_it_identity(Matris& matris){
    for(int i = 0 ; i < 4 ; i++){
        for(int j = 0;j < 4 ; j++){
            if(i==j){
                matris.m[i][j] = 1;
            }
            else{
                matris.m[i][j] = 0;
            }
        }
    }
}


Matris make_translation_matris(const Transformation& t){
    Matris temp;

    make_it_identity(temp);

    temp.m[0][3] = t.value.a;
    temp.m[1][3] = t.value.b;
    temp.m[2][3] = t.value.c;

    return temp;
}

Matris make_scaling_matris(const Transformation& t){
    Matris temp;

    make_it_identity(temp);

    temp.m[0][0] = t.value.a;
    temp.m[1][1] = t.value.b;
    temp.m[2][2] = t.value.c;

    return temp;
}

Matris make_composite_rotation_matris(const Vec3& axis , float angle){
    Vec3 u;
    u = normalize(axis);

    Vec3 v;
    float a ,b,c;
    a = fabs(u.a);
    b = fabs(u.b);
    c = fabs(u.c);

    if(a <= b && a <= c){
        v.a = 0;
        v.b = -(u.c);
        v.c = u.b;
    }
    else if( b <= a && b <= c){
        v.b = 0;
        v.a = -(u.c);
        v.c = u.a;
    }
    else{
        v.c = 0;
        v.a = -(u.b);
        v.b = u.a;
    }

    v = normalize(v);

    Vec3 w = cross(u,v);

    Matris rotation_matris;make_it_identity(rotation_matris);


    rotation_matris.m[1][1] = cos(angle * PI / 180);
    rotation_matris.m[1][2] = - sin(angle * PI / 180);
    rotation_matris.m[2][1] = sin(angle * PI / 180);
    rotation_matris.m[2][2] = cos(angle * PI / 180);


    Matris M;make_it_identity(M);
    Matris Minusone;make_it_identity(Minusone);

    M.m[0][0] = u.a;M.m[0][1] = u.b;M.m[0][2] = u.c;M.m[0][3] = 0;
    M.m[1][0] = v.a;M.m[1][1] = v.b;M.m[1][2] = v.c;M.m[1][3] = 0;
    M.m[2][0] = w.a;M.m[2][1] = w.b;M.m[2][2] = w.c;M.m[2][3] = 0;
    M.m[3][0] = 0;M.m[3][1] = 0;M.m[3][2] = 0;M.m[3][3] = 1;


    Minusone.m[0][0] = u.a;Minusone.m[0][1] = v.a;Minusone.m[0][2] = w.a;Minusone.m[0][3] = 0;
    Minusone.m[1][0] = u.b;Minusone.m[1][1] = v.b;Minusone.m[1][2] = w.b;Minusone.m[1][3] = 0;
    Minusone.m[2][0] = u.c;Minusone.m[2][1] = v.c;Minusone.m[2][2] = w.c;Minusone.m[2][3] = 0;
    Minusone.m[3][0] = 0;Minusone.m[3][1] = 0;Minusone.m[3][2] = 0;Minusone.m[3][3] = 1;

    Matris result;

    result = matrisproduct(Minusone , rotation_matris);
    result = matrisproduct(result , M);

    return result;
}

Matris make_matris_of_instance(const Instance& instance){
    Matris result;make_it_identity(result);
    for(int i = 0; i < instance.transformations.size() ; i++ ){
        Transformation t = instance.transformations[i];
        if(t.type == "translation"){
            Matris temp1 = make_translation_matris(t);
            result = matrisproduct(temp1 , result);
        }
        else if(t.type == "scaling"){
            Matris temp1 = make_scaling_matris(t);
            result = matrisproduct(temp1 , result);

        }
        else{
            Matris temp1 = make_composite_rotation_matris(t.value , t.angle);
            result = matrisproduct(temp1 , result);
        }
        
    }
    return result;
}

void fix_camera_axises(Camera& camera){
    camera.gaze = normalize(camera.gaze);
    camera.w = -(camera.gaze);
    camera.up = normalize(camera.up);
    camera.u = normalize(cross(camera.gaze , camera.up));
    camera.v = normalize(cross(camera.w , camera.u));
}

Matris make_mcam(Camera& camera){
    fix_camera_axises(camera);
    Matris mcam;
    make_it_identity(mcam);

    mcam.m[0][0] = camera.u.a;mcam.m[0][1] = camera.u.b;mcam.m[0][2] = camera.u.c;mcam.m[0][3] = -(dot(camera.u , camera.e));
    mcam.m[1][0] = camera.v.a;mcam.m[1][1] = camera.v.b;mcam.m[1][2] = camera.v.c;mcam.m[1][3] = -(dot(camera.v , camera.e));
    mcam.m[2][0] = camera.w.a;mcam.m[2][1] = camera.w.b;mcam.m[2][2] = camera.w.c;mcam.m[2][3] = -(dot(camera.w , camera.e));
    return mcam;
}


ScreenVertex p2sc(const Vertex& first_point , const Matris& transform_instance , const Matris& mcam , const Matris& projection , const Matris& vp){
    Vec4 first_pointin4 = {first_point.position.a , first_point.position.b , first_point.position.c ,  1};
    first_pointin4 = matriscarpipoint(transform_instance , first_pointin4);
    Vec4 pos_relative_to_cam = matriscarpipoint(mcam , first_pointin4);
    Vec4 after_projection = matriscarpipoint(projection , pos_relative_to_cam);
    Vec4 temp = after_projection;
    temp = {temp.m[0] / temp.m[3] , temp.m[1] / temp.m[3] , temp.m[2] / temp.m[3] , 1};
    Vec4 temp2 = matriscarpipoint(vp , temp);
    ScreenVertex sc;
    sc.color = first_point.color;
    sc.x = temp2.m[0];
    sc.y = temp2.m[1];
    sc.z = temp2.m[2];
    return sc;
}
Vec4 p2sc_part1(const Vertex& first_point , const Matris& transform_instance , const Matris& mcam , const Matris& projection){
    Vec4 first_pointin4 = {first_point.position.a , first_point.position.b , first_point.position.c ,  1};
    first_pointin4 = matriscarpipoint(transform_instance , first_pointin4);
    Vec4 pos_relative_to_cam = matriscarpipoint(mcam , first_pointin4);
    Vec4 after_projection = matriscarpipoint(projection , pos_relative_to_cam);
    return after_projection;
}
ScreenVertex p2sc_part2(const Vertex& first_point , Vec4 after_projection, const Matris& vp){
    Vec4 temp = after_projection;
    temp = {temp.m[0] / temp.m[3] , temp.m[1] / temp.m[3] , temp.m[2] / temp.m[3] , 1};
    Vec4 temp2 = matriscarpipoint(vp , temp);
    ScreenVertex sc;
    sc.color = first_point.color;
    sc.x = temp2.m[0];
    sc.y = temp2.m[1];
    sc.z = temp2.m[2];
    return sc;
}

bool clipping(Vec4& v1, Vec4& v2, Vec3& color1, Vec3& color2) {
    float d1, d2, t;

    // SOL (x >= -w)
    d1 = v1.m[0] + v1.m[3];
    d2 = v2.m[0] + v2.m[3];
    if (d1 < 0 && d2 < 0) return false;
    else if (d1 < 0) {
        t = d1 / (d1 - d2);
        v1.m[0] += t * (v2.m[0] - v1.m[0]);
        v1.m[1] += t * (v2.m[1] - v1.m[1]);
        v1.m[2] += t * (v2.m[2] - v1.m[2]);
        v1.m[3] += t * (v2.m[3] - v1.m[3]);
        color1.a += t * (color2.a - color1.a);
        color1.b += t * (color2.b - color1.b);
        color1.c += t * (color2.c - color1.c);
    }
    else if (d2 < 0) {
        t = d1 / (d1 - d2);
        v2.m[0] = v1.m[0] + t * (v2.m[0] - v1.m[0]);
        v2.m[1] = v1.m[1] + t * (v2.m[1] - v1.m[1]);
        v2.m[2] = v1.m[2] + t * (v2.m[2] - v1.m[2]);
        v2.m[3] = v1.m[3] + t * (v2.m[3] - v1.m[3]);
        color2.a = color1.a + t * (color2.a - color1.a);
        color2.b = color1.b + t * (color2.b - color1.b);
        color2.c = color1.c + t * (color2.c - color1.c);
    }

    // SAĞ (x <= w)
    d1 = v1.m[3] - v1.m[0];
    d2 = v2.m[3] - v2.m[0];
    if (d1 < 0 && d2 < 0) return false;
    else if (d1 < 0) {
        t = d1 / (d1 - d2);
        v1.m[0] += t * (v2.m[0] - v1.m[0]);
        v1.m[1] += t * (v2.m[1] - v1.m[1]);
        v1.m[2] += t * (v2.m[2] - v1.m[2]);
        v1.m[3] += t * (v2.m[3] - v1.m[3]);
        color1.a += t * (color2.a - color1.a);
        color1.b += t * (color2.b - color1.b);
        color1.c += t * (color2.c - color1.c);
    }
    else if (d2 < 0) {
        t = d1 / (d1 - d2);
        v2.m[0] = v1.m[0] + t * (v2.m[0] - v1.m[0]);
        v2.m[1] = v1.m[1] + t * (v2.m[1] - v1.m[1]);
        v2.m[2] = v1.m[2] + t * (v2.m[2] - v1.m[2]);
        v2.m[3] = v1.m[3] + t * (v2.m[3] - v1.m[3]);
        color2.a = color1.a + t * (color2.a - color1.a);
        color2.b = color1.b + t * (color2.b - color1.b);
        color2.c = color1.c + t * (color2.c - color1.c);
    }

    // ÜST (y <= w)
    d1 = v1.m[3] - v1.m[1];
    d2 = v2.m[3] - v2.m[1];
    if (d1 < 0 && d2 < 0) return false;
    else if (d1 < 0) {
        t = d1 / (d1 - d2);
        v1.m[0] += t * (v2.m[0] - v1.m[0]);
        v1.m[1] += t * (v2.m[1] - v1.m[1]);
        v1.m[2] += t * (v2.m[2] - v1.m[2]);
        v1.m[3] += t * (v2.m[3] - v1.m[3]);
        color1.a += t * (color2.a - color1.a);
        color1.b += t * (color2.b - color1.b);
        color1.c += t * (color2.c - color1.c);
    }
    else if (d2 < 0) {
        t = d1 / (d1 - d2);
        v2.m[0] = v1.m[0] + t * (v2.m[0] - v1.m[0]);
        v2.m[1] = v1.m[1] + t * (v2.m[1] - v1.m[1]);
        v2.m[2] = v1.m[2] + t * (v2.m[2] - v1.m[2]);
        v2.m[3] = v1.m[3] + t * (v2.m[3] - v1.m[3]);
        color2.a = color1.a + t * (color2.a - color1.a);
        color2.b = color1.b + t * (color2.b - color1.b);
        color2.c = color1.c + t * (color2.c - color1.c);
    }

    // ALT (y >= -w)
    d1 = v1.m[1] + v1.m[3];
    d2 = v2.m[1] + v2.m[3];
    if (d1 < 0 && d2 < 0) return false;
    else if (d1 < 0) {
        t = d1 / (d1 - d2);
        v1.m[0] += t * (v2.m[0] - v1.m[0]);
        v1.m[1] += t * (v2.m[1] - v1.m[1]);
        v1.m[2] += t * (v2.m[2] - v1.m[2]);
        v1.m[3] += t * (v2.m[3] - v1.m[3]);
        color1.a += t * (color2.a - color1.a);
        color1.b += t * (color2.b - color1.b);
        color1.c += t * (color2.c - color1.c);
    }
    else if (d2 < 0) {
        t = d1 / (d1 - d2);
        v2.m[0] = v1.m[0] + t * (v2.m[0] - v1.m[0]);
        v2.m[1] = v1.m[1] + t * (v2.m[1] - v1.m[1]);
        v2.m[2] = v1.m[2] + t * (v2.m[2] - v1.m[2]);
        v2.m[3] = v1.m[3] + t * (v2.m[3] - v1.m[3]);
        color2.a = color1.a + t * (color2.a - color1.a);
        color2.b = color1.b + t * (color2.b - color1.b);
        color2.c = color1.c + t * (color2.c - color1.c);
    }

    // YAKIN (z >= -w)
    d1 = v1.m[2] + v1.m[3];
    d2 = v2.m[2] + v2.m[3];
    if (d1 < 0 && d2 < 0) return false;
    else if (d1 < 0) {
        t = d1 / (d1 - d2);
        v1.m[0] += t * (v2.m[0] - v1.m[0]);
        v1.m[1] += t * (v2.m[1] - v1.m[1]);
        v1.m[2] += t * (v2.m[2] - v1.m[2]);
        v1.m[3] += t * (v2.m[3] - v1.m[3]);
        color1.a += t * (color2.a - color1.a);
        color1.b += t * (color2.b - color1.b);
        color1.c += t * (color2.c - color1.c);
    }
    else if (d2 < 0) {
        t = d1 / (d1 - d2);
        v2.m[0] = v1.m[0] + t * (v2.m[0] - v1.m[0]);
        v2.m[1] = v1.m[1] + t * (v2.m[1] - v1.m[1]);
        v2.m[2] = v1.m[2] + t * (v2.m[2] - v1.m[2]);
        v2.m[3] = v1.m[3] + t * (v2.m[3] - v1.m[3]);
        color2.a = color1.a + t * (color2.a - color1.a);
        color2.b = color1.b + t * (color2.b - color1.b);
        color2.c = color1.c + t * (color2.c - color1.c);
    }

    // UZAK (z <= w)
    d1 = v1.m[3] - v1.m[2];
    d2 = v2.m[3] - v2.m[2];
    if (d1 < 0 && d2 < 0) return false;
    else if (d1 < 0) {
        t = d1 / (d1 - d2);
        v1.m[0] += t * (v2.m[0] - v1.m[0]);
        v1.m[1] += t * (v2.m[1] - v1.m[1]);
        v1.m[2] += t * (v2.m[2] - v1.m[2]);
        v1.m[3] += t * (v2.m[3] - v1.m[3]);
        color1.a += t * (color2.a - color1.a);
        color1.b += t * (color2.b - color1.b);
        color1.c += t * (color2.c - color1.c);
    }
    else if (d2 < 0) {
        t = d1 / (d1 - d2);
        v2.m[0] = v1.m[0] + t * (v2.m[0] - v1.m[0]);
        v2.m[1] = v1.m[1] + t * (v2.m[1] - v1.m[1]);
        v2.m[2] = v1.m[2] + t * (v2.m[2] - v1.m[2]);
        v2.m[3] = v1.m[3] + t * (v2.m[3] - v1.m[3]);
        color2.a = color1.a + t * (color2.a - color1.a);
        color2.b = color1.b + t * (color2.b - color1.b);
        color2.c = color1.c + t * (color2.c - color1.c);
    }

    return true;
}

void wireframe(const ScreenVertex& v1 , const ScreenVertex& v2 , Image& image){
    int y0 = std::lround(v1.y);

    int y1 = std::lround(v2.y);

    int x1 = std::lround(v2.x);

    int x0 = std::lround(v1.x);

    x0 = std::max(x0 , 0);
    x0 = std::min(x0 , image.width-1);

    x1 = std::max(x1 , 0);
    x1 = std::min(x1 , image.width-1);

    y0 = std::max(y0 , 0);
    y0 = std::min(y0 , image.height-1);

    y1 = std::max(y1, 0);
    y1 = std::min(y1 , image.height-1);

    float slope = (float(y1 - y0) / (x1 -x0));
    if(slope < 1 && slope >= 0){
        ScreenVertex newv1 , newv2;
        newv1 = v1;
        newv2 = v2;
        if(x1 < x0){
            std::swap(x0,x1);
            std::swap(y0,y1);
            newv1 = v2;
            newv2 = v1;
        }

        int y = y0;
        float d = (y0-y1) + 0.5 * (x1-x0);

        int step = 0;
        int tot_step = x1 -x0;

    
        for(int x = x0 ; x <= x1 ; x++){
            set_pixel(image , x , y ,  newv1.color * (1- (float(step) / tot_step))  + newv2.color * (float(step) / tot_step) );
            step += 1;
            if(d < 0){
                y = y+1;
                d += (y0 - y1) + (x1-x0);
            }
            else{
                d += (y0 - y1);
            }
    
        }
    }
    else if(slope >= 1){
        ScreenVertex newv1 , newv2;
        newv1 = v1;
        newv2 = v2;
        if(y0 > y1){
            std::swap(y0,y1);
            std::swap(x0,x1);
            newv1 = v2;
            newv2 = v1;
        }
        int step = 0;
        int tot_step = y1 - y0;
        int x = x0;
        float d = 0.5 * (y0 -y1) + (x1-x0);
        for(int y = y0 ; y <= y1 ; y++){
            set_pixel(image , x , y ,  newv1.color * (1- (float(step) / tot_step))  + newv2.color * (float(step) / tot_step));
            step += 1;
            if(d > 0){
                x = x+1;
                d += (x1-x0) + (y0-y1);
            }
            else{
                d += (x1-x0);
            }
    
        }
        
    }
    else if(slope < 0 && slope > -1){
        ScreenVertex newv1 , newv2;
        newv1 = v1;
        newv2 = v2;
        if(x0 > x1){
            std::swap(y0,y1);
            std::swap(x0,x1);
            newv1 = v2;
            newv2 = v1;
        }
        int step = 0;
        int tot_step = x1-x0;
        int y = y0;
        float d = (y0-y1) - (0.5 * (x1-x0));
    
        for(int x = x0 ; x <= x1 ; x++){
            set_pixel(image , x , y , newv1.color * (1- (float(step) / tot_step))  + newv2.color * (float(step) / tot_step));
            step += 1;
            if(d > 0){
                y = y-1;
                d += (y0 - y1) + (x0-x1);
            }
            else{
                d += (y0 - y1);
            }
        }
    }
    else{
        ScreenVertex newv1 , newv2;
        newv1 = v1;
        newv2 = v2;
        if(y0 > y1){
            std::swap(y0,y1);
            std::swap(x0,x1);
            newv1 = v2;
            newv2 = v1;
        }
        int step = 0;
        int tot_step = y1-y0;
        int x = x0;
        float d = (x1-x0) + (0.5 * (y1-y0));
        for(int y = y0 ; y <= y1 ; y++){
            set_pixel(image , x , y , newv1.color * (1- (float(step) / tot_step))  + newv2.color * (float(step) / tot_step));
            step += 1;
            if(d < 0){
                x = x-1;
                d += (x1-x0) + (y1-y0);
            }
            else{
                d += (x1-x0);
            }
        }
    }
}











int main(int argc , char* argv[]){

    if(argc < 2){
        std::cerr << "Kullanım senaryosu ./restarizer <input.json>" << std::endl;
        return 1;

    }
    
    Scene scene  = loadscene(argv[1]);
    
    

    for(int i = 0 ; i < scene.cameras.size() ; i++){
        Camera current_camera = scene.cameras[i];
        ImagePlane current_image_plane = current_camera.image_plane;
        float r , l, t ,b ,n,f;
        std::vector<float> zbuffer(current_image_plane.hres * current_image_plane.vres , 1);


        r = current_image_plane.r;
        l = current_image_plane.l;
        t = current_image_plane.t;
        b = current_image_plane.b;
        n = current_image_plane.n;
        f = current_image_plane.f;

        Matris projection;
        Matris mcam = make_mcam(current_camera);
        Matris ortogonal;
        make_it_identity(ortogonal);
        ortogonal.m[0][0] = 2/ (r-l); ortogonal.m[0][3] = -((r+l) / (r-l));
        ortogonal.m[1][1] = 2/ (t-b); ortogonal.m[1][3] = -((t+b) / (t-b));
        ortogonal.m[2][2] = 2/ (n-f); ortogonal.m[2][3] = -((n+f) / (f-n));
        projection = ortogonal;
        if(current_camera.type == "perspective"){
            Matris mp2o;
            make_it_identity(mp2o);
            mp2o.m[0][0] = n;mp2o.m[1][1] = n;mp2o.m[2][2] = f+n;mp2o.m[2][3] = f*n;mp2o.m[3][2] = -1;mp2o.m[3][3] = 0;
            projection = matrisproduct(ortogonal , mp2o);
        }

        Matris vp;
        make_it_identity(vp);
        vp.m[0][0] = current_image_plane.hres / 2.f;vp.m[0][3] = (current_image_plane.hres / 2.f) - 0.5;
        vp.m[1][1] = current_image_plane.vres / 2.f;vp.m[1][3] = (current_image_plane.vres / 2.f) - 0.5;
        vp.m[2][2] = 1 / 2.f;vp.m[2][3] = 1 / 2.f;

        Image image = create_image(current_image_plane.hres, current_image_plane.vres, scene.backgroundcolor);
        

        for(int j = 0 ; j < scene.instances.size() ; j++){
            Instance current_instance = scene.instances[j];
            Matris transform_instance = make_matris_of_instance(current_instance);
            int meshid = current_instance.mesh_id;
            const Mesh& current_mesh = scene.meshes[meshid - 1];
            for(int k = 0 ; k < current_mesh.triangles.size(); k++){
                Int3 current_int3 = current_mesh.triangles[k];
                Vertex first_point = scene.vertices[current_int3.a - 1];
                Vertex second_point = scene.vertices[current_int3.b - 1];
                Vertex third_point = scene.vertices[current_int3.c - 1];
                if(scene.culling == true){
                    Vec4 A1 = {first_point.position.a , first_point.position.b , first_point.position.c , 1};
                    Vec4 A = matriscarpipoint(transform_instance , A1);
                    Vec4 A2 = matriscarpipoint(mcam , A);
    
                    Vec4 B1 = {second_point.position.a , second_point.position.b , second_point.position.c , 1};
                    Vec4 B = matriscarpipoint(transform_instance , B1);
                    Vec4 B2 = matriscarpipoint(mcam , B);
    
    
                    Vec4 C1 = {third_point.position.a , third_point.position.b , third_point.position.c , 1};
                    Vec4 C = matriscarpipoint(transform_instance , C1);
                    Vec4 C2 = matriscarpipoint(mcam , C);
    
                    Vec3 A3 = {A2.m[0] ,A2.m[1] , A2.m[2]};
                    Vec3 B3 = {B2.m[0] ,B2.m[1] , B2.m[2]};
                    Vec3 C3 = {C2.m[0] ,C2.m[1] , C2.m[2]};
    
                    Vec3 normal = cross(B3-A3 , C3 -A3);
    
                    if(dot(A3 , normal) > 0 ){
                        continue;
                    }
                }
                // Buraya p2sc first part gelcek ve bu operasyona alfa dedim.
                Vec4 alfa1 = p2sc_part1(first_point , transform_instance , mcam , projection);
                Vec4  alfa2= p2sc_part1(second_point , transform_instance , mcam , projection);
                Vec4 alfa3 = p2sc_part1(third_point , transform_instance , mcam , projection);


                // ScreenVertex point1 = p2sc(first_point , transform_instance , mcam , projection , vp);
                // ScreenVertex point2 = p2sc(second_point , transform_instance , mcam , projection , vp);
                // ScreenVertex point3 = p2sc(third_point , transform_instance , mcam , projection , vp);

                if(current_instance.instance_type == "wireframe"){
                    // p2sc part2 den önce clippin yapcaz beybi beybi
                    Vec4 tempalfa1 = alfa1;
                    Vec4 tempalfa2 = alfa2;
                    Vec4 tempalfa3 = alfa3;

                    Vec3 tempcolor1 = first_point.color;
                    Vec3 tempcolor2 = second_point.color;
                    Vec3 tempcolor3 = third_point.color;


                    if(clipping(tempalfa1 , tempalfa2 , tempcolor1 , tempcolor2)){
                        ScreenVertex point1 = p2sc_part2(first_point , tempalfa1 , vp);
                        ScreenVertex point2 = p2sc_part2(second_point ,tempalfa2 ,vp );
                        point1.color = tempcolor1;
                        point2.color = tempcolor2;
                        wireframe(point1 , point2 , image);
                    }
                    Vec4 tempalfa1_1 = alfa1;
                    Vec4 tempalfa2_1 = alfa2;
                    Vec4 tempalfa3_1 = alfa3;

                    Vec3 tempcolor1_1 = first_point.color;
                    Vec3 tempcolor2_1 = second_point.color;
                    Vec3 tempcolor3_1 = third_point.color;

                    if(clipping(tempalfa2_1 , tempalfa3_1 , tempcolor2_1 , tempcolor3_1)){
                        ScreenVertex point2 = p2sc_part2(second_point , tempalfa2_1 , vp);
                        ScreenVertex point3 = p2sc_part2(third_point , tempalfa3_1 , vp);
                        point2.color = tempcolor2_1;
                        point3.color = tempcolor3_1;
                        wireframe(point2 , point3 , image);
                    }

                    Vec4 tempalfa1_2 = alfa1;
                    Vec4 tempalfa2_2 = alfa2;
                    Vec4 tempalfa3_2 = alfa3;

                    Vec3 tempcolor1_2 = first_point.color;
                    Vec3 tempcolor2_2 = second_point.color;
                    Vec3 tempcolor3_2 = third_point.color;

                    if(clipping(tempalfa3_2 , tempalfa1_2 , tempcolor3_2 , tempcolor1_2)){
                        ScreenVertex point3 = p2sc_part2(third_point , tempalfa3_2 , vp);
                        ScreenVertex point1 = p2sc_part2(first_point, tempalfa1_2 , vp);
                        point3.color = tempcolor3_2;
                        point1.color = tempcolor1_2;
                        wireframe(point3 , point1 , image);
                    }

                }
                else{
                    ScreenVertex point1 = p2sc_part2(first_point , alfa1 , vp);
                    ScreenVertex point2 = p2sc_part2(second_point , alfa2 , vp);
                    ScreenVertex point3 = p2sc_part2(third_point , alfa3 , vp);
                    float v1x = point1.x;float v1y = point1.y;
                    float v2x = point2.x;float v2y = point2.y;
                    float v3x = point3.x;float v3y = point3.y;
    
    
    
    
                    int min_x = floor(std::min({point1.x , point2.x , point3.x}));
                    int max_x = ceil(std::max({point1.x , point2.x , point3.x}));
                    int min_y = floor(std::min({point1.y , point2.y , point3.y}));
                    int max_y = ceil(std::max({point1.y , point2.y , point3.y}));
    
                    float detA = ((v2x - v1x) * (v3y - v1y)) - ((v3x - v1x) * (v2y - v1y));
    
    
                    for(int p = min_x ; p < max_x ; p++){
                        for(int l = min_y ; l < max_y ; l++){
                            float detforbeta = ((p-v1x) * (v3y - v1y)) - ((l-v1y) * (v3x - v1x));
                            float beta = detforbeta / detA;
    
                            float detforgamma = ((v2x - v1x) * (l - v1y)) - ((p-v1x) * (v2y - v1y));
                            float gamma = detforgamma/detA;
    
                            if(beta + gamma <= 1 && beta >= 0 && gamma >=0){
                                float alfa = (1 - beta) - gamma;
                                Vec3 color = (point1.color * alfa) + (point2.color * beta) + (point3.color * gamma);
                                float z = (point1.z *alfa) + (point2.z * beta) + (point3.z * gamma);
                                if(z <= zbuffer[current_image_plane.hres * l + p]){
                                    set_pixel(image , p , l , color);
                                    zbuffer[current_image_plane.hres * l + p] = z;
                                }
                            }
    
                            
                            
    
                        }
                    }
                    

                }
            }

        }
        write_ppm(image, current_camera.output_name);
    }
    return 0;
}