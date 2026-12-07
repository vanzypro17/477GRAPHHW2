#ifndef VEC3_H
#define VEC3_H

#include "parser.h"
#include <cmath>

inline Vec3 operator+(Vec3 u , Vec3 v){
    Vec3 sonuc;
    sonuc.a = u.a + v.a;
    sonuc.b = u.b + v.b;
    sonuc.c = u.c + v.c;
    return sonuc;
}

inline Vec3 operator-(Vec3 u , Vec3 v){
    Vec3 sonuc;
    sonuc.a = u.a - v.a;
    sonuc.b = u.b - v.b;
    sonuc.c = u.c - v.c;
    return sonuc;
}

inline Vec3 operator-(Vec3 u){
    Vec3 sonuc;
    sonuc.a = -(u.a);
    sonuc.b = -(u.b);
    sonuc.c = -(u.c);

    return sonuc;

}

inline Vec3 operator*(Vec3 u , float s){
    Vec3 sonuc;
    sonuc.a = u.a * s;
    sonuc.b = u.b * s;
    sonuc.c = u.c * s;
    return sonuc;

}

inline float dot(Vec3 u , Vec3 v){
    float sonuc = (u.a * v.a) + (u.b * v.b) + (u.c * v.c);
    return sonuc;

}


inline Vec3 cross(Vec3 u, Vec3 v){
    Vec3 sonuc;
    sonuc.a = (u.b * v.c)  - (u.c * v.b);
    sonuc.b = (u.c * v.a) - (u.a * v.c);
    sonuc.c = (u.a * v.b) - (u.b * v.a);

    return sonuc;
}

inline float length(Vec3 u){
    float bir = u.a;
    float iki = u.b;
    float uc = u.c;

    return sqrt(bir*bir + iki * iki + uc*uc);

}

inline Vec3 normalize(Vec3 u){
    float len = length(u);
    Vec3 sonuc;
    sonuc.a = u.a / len;
    sonuc.b = u.b / len;
    sonuc.c = u.c / len;
    return sonuc;
}

inline Vec3 chandot(Vec3 u , Vec3 v){
    Vec3 sonuc;
    sonuc.a = u.a * v.a;
    sonuc.b = u.b * v.b;
    sonuc.c = u.c * v.c;
    return sonuc;

}


#endif
