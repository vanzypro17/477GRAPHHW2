#include <stdio.h>
#include <iostream>
#include "parser.h"
#include "vec3.h"

const float PI = 3.14159265358979f;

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









int main(int argc , char* argv[]){

    if(argc < 2){
        std::cerr << "Kullanım senaryosu ./restarizer <input.json>" << std::endl;
        return 1;

    }
    
    Scene scene  = loadscene(argv[1]);






    return 0;
}