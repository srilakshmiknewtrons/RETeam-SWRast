#include <vector>
#include <fstream>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>
#include <fmt/core.h>
#include <glm/glm.hpp>
std::vector<glm::vec3> createImage(int width, int height, const glm::vec3& color)
{
    std::vector<glm::vec3> pixels(width * height, color);
    return pixels;
}

void writeBMP(const std::vector<glm::vec3>& pixels, int width, int height, const char* filename)
{
    std::vector<unsigned char> data(width * height * 3);
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            const glm::vec3& pixel = pixels[y * width + x];
            int index = ((height - 1 - y) * width + x) * 3;
            data[index] = (unsigned char)(glm::clamp(pixel.r, 0.0f, 1.0f) * 255.0f);
            data[index + 1] = (unsigned char)(glm::clamp(pixel.g, 0.0f, 1.0f) * 255.0f);
            data[index + 2] = (unsigned char)(glm::clamp(pixel.b, 0.0f, 1.0f) * 255.0f);
        }
    }

    stbi_write_bmp(filename, width, height, 3, data.data());
}
void Tworectangles(std::vector<glm::vec3>& img, int width, int height)
{
    //represents the size of rect  , if want we can change size of the rect by /2, /3,/4 
    int innerrows = height / 5;
    int innercols = width / 5;

    int startrow = (height - innerrows) / 2;
    int startcol = (width - innercols) / 4;

    for (int y = startrow; y < innerrows + startrow; y++) {
        for (int x = startcol; x < innercols + startcol; x++) {
            img[y * width + x] = glm::vec3(1.0, 0.0, 0.0);
        }
    }
    for (int y = startrow; y < innerrows + startrow; y++) {
        for (int x = startcol + 2 * innercols; x < innercols + startcol + 2 * innercols; x++) {
            img[y * width + x] = glm::vec3(0.0, 1.0, 0.0);
        }
    }
}
int main()
{
    int height = 512;
    int width = 512;
    std::vector<glm::vec3> img = createImage(512, 512, glm::vec3(0.0, 0.0, 0.5));
    Tworectangles(img, width, height);
    writeBMP(img, 512, 512, "test.bmp");
    fmt::print("Akhi");

    return EXIT_SUCCESS;
}