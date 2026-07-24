#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdlib>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#include <fmt/core.h>
#include <glm/glm.hpp>

std::vector<glm::vec3> createImage(int width, int height, const glm::vec3& color)
{
    return std::vector<glm::vec3>(width * height, color);
}

void writeBMP(const std::vector<glm::vec3>& pixels,
    int width,
    int height,
    const char* filename)
{
    std::vector<unsigned char> data(width * height * 3);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            const glm::vec3& pixel = pixels[y * width + x];

            int index = ((height - 1 - y) * width + x) * 3;

            data[index] = (unsigned char)(glm::clamp(pixel.r, 0.0f, 1.0f) * 255);
            data[index + 1] = (unsigned char)(glm::clamp(pixel.g, 0.0f, 1.0f) * 255);
            data[index + 2] = (unsigned char)(glm::clamp(pixel.b, 0.0f, 1.0f) * 255);
        }
    }

    stbi_write_bmp(filename, width, height, 3, data.data());
}


int main()
{
    int width = 512;
    int height = 512;
    std::vector<glm::vec3> img = createImage(width, height, glm::vec3(0.0, 0.5, 0.6));
    
    writeBMP(img, width, height, "test.bmp");
    fmt::print("changing colour Successfully!\n");
    return EXIT_SUCCESS;
}