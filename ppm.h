#ifndef PPM_H
#define PPM_H

// Bu dosya AI ile yazildi (odev kurali: PPM cikti asamasi icin serbest).

#include "parser.h"   // Vec3 icin
#include <string>
#include <vector>

// Ekrana cizecegimiz resim. Renkler once burada birikir, en sonda dosyaya yazilir.
struct Image{
    int width;
    int height;
    std::vector<Vec3> pixels;   // width * height tane renk
};

// Arka plan rengiyle doldurulmus bos bir resim olusturur.
Image create_image(int width, int height, const Vec3& background);

// (x, y) pikselini boyar. (0,0) SOL ALT pikseldir. Resim disindaki pikseller yok sayilir.
void set_pixel(Image& image, int x, int y, const Vec3& color);

// Resmi P3 formatinda dosyaya yazar.
void write_ppm(const Image& image, const std::string& filename);

#endif
