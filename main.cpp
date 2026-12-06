#include <stdio.h>
#include <iostream>
#include "parser.h"
#include "vec3.h"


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









int main(int argc , char* argv[]){

    if(argc < 2){
        std::cerr << "Kullanım senaryosu ./restarizer <input.json>" << std::endl;
        return 1;

    }
    
    Scene scene  = loadscene(argv[1]);






    return 0;
}