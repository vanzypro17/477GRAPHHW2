// Bu dosya AI ile yazildi (odev kurali: PPM cikti asamasi icin serbest).

#include "ppm.h"
#include <fstream>
#include <iostream>

Image create_image(int width, int height, const Vec3& background){
    Image image;
    image.width = width;
    image.height = height;
    image.pixels.assign(width * height, background);
    return image;
}

void set_pixel(Image& image, int x, int y, const Vec3& color){
    // resmin disina yazmaya calisirsak program cokmesin
    if(x < 0 || x >= image.width){
        return;
    }
    if(y < 0 || y >= image.height){
        return;
    }

    int index = y * image.width + x;
    image.pixels[index] = color;
}

// Renk kanalini [0, 255] araligina kisitlar ve kusurati atar (sartname: 254.9 -> 254)
static int to_color_value(float value){
    if(value < 0){
        return 0;
    }
    if(value > 255){
        return 255;
    }
    return static_cast<int>(value);
}

void write_ppm(const Image& image, const std::string& filename){
    std::ofstream file(filename);
    if(!file){
        std::cerr << "Dosya acilamadi: " << filename << std::endl;
        return;
    }

    file << "P3\n";
    file << "# " << filename << "\n";
    file << image.width << " " << image.height << "\n";
    file << "255\n";

    // PPM yukaridan asagi yazilir, bizde ise y = 0 en alt satir.
    // O yuzden en ust satirdan (height - 1) baslayip 0'a iniyoruz.
    for(int y = image.height - 1; y >= 0; y--){
        for(int x = 0; x < image.width; x++){
            const Vec3& color = image.pixels[y * image.width + x];
            file << to_color_value(color.a) << " "
                 << to_color_value(color.b) << " "
                 << to_color_value(color.c) << " ";
        }
        file << "\n";
    }
}
