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
// Draw line between two points
void DrawLine(std::vector<glm::vec3>& img,
    int width,
    int height,
    glm::vec2 start,
    glm::vec2 end)
{
    float dx = end.x - start.x;
    float dy = end.y - start.y;
    int steps = (int)std::max(std::abs(dx), std::abs(dy));
    float xIncrement = dx / steps;
    float yIncrement = dy / steps;
    float x = start.x;
    float y = start.y;
    for (int i = 0; i <= steps; i++)
    {
        if (x >= 0 && x < width && y >= 0 && y < height)
        {
            img[(int)y * width + (int)x] = glm::vec3(1.0, 0.0, 0.0);
        }

        x += xIncrement;
        y += yIncrement;
    }
}

void DrawQuad(std::vector<glm::vec3>& img, int width, int height, glm::vec2 A, glm::vec2 B, glm::vec2 C, glm::vec2 D)
{
    DrawLine(img, width, height, A, B);
    DrawLine(img, width, height, B, C);
    DrawLine(img, width, height, C, D);
    DrawLine(img, width, height, D, A);

}
void FillQuad(std::vector<glm::vec3>& img,
    int width,
    int height,
    glm::vec2 A,
    glm::vec2 B,
    glm::vec2 C,
    glm::vec2 D)
{
    for (int y = (int)A.y; y <= (int)D.y; y++)
    {
        for (int x = (int)A.x; x <= (int)B.x; x++)
        {
            img[y * width + x] = glm::vec3(1.0f, 0.0f, 0.0f);
        }
    }
}
int main()
{
    int width = 512;
    int height = 512;
    std::vector<glm::vec3> img = createImage(width, height, glm::vec3(0.0, 0.5, 0.0));
    glm::vec2 A(100, 100);
    glm::vec2 B(300, 100);
    glm::vec2 C(300, 250);
    glm::vec2 D(100, 250);
    DrawQuad(img, width, height, A, B, C, D);
    FillQuad(img, width, height, A, B, C, D);
    writeBMP(img, width, height, "quad.bmp");
    fmt::print("Quad Drawn Successfully!\n");
    return EXIT_SUCCESS;
}