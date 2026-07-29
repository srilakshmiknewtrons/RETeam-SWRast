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
const float PI = 3.14159265359f;

void DrawCircleUsingTriangles(std::vector<glm::vec3>& img,
    int width,
    int height,
    glm::vec2 center,
    float radius)
{
    const int segments = 32;

    std::vector<glm::vec2> vertices;

    float angleStep = (2.0f * PI) / segments;

    
    for (int i = 0; i < segments; i++)
    {
        float angle = i * angleStep;

        float x = center.x + radius * cos(angle);
        float y = center.y + radius * sin(angle);

        vertices.push_back(glm::vec2(x, y));
    }

    for (int i = 0; i < segments; i++)
    {
        DrawLine(img, width, height, vertices[i],vertices[(i + 1) % segments]);
    }
    for (int i = 0; i < segments; i++)
    {
        DrawLine(img, width, height, center, vertices[i]);
    }
    
}

int main()
{
    int width = 512;
    int height = 512;
    std::vector<glm::vec3> img = createImage(width, height, glm::vec3(0.0f, 0.5f, 0.0f));
    glm::vec2 center(256, 256);
    float radius = 150.0f;
    DrawCircleUsingTriangles(img, width, height, center, radius);
    writeBMP(img, width, height, "circle.bmp");
    fmt::print("Circle Drawn Successfully!\n");
    return EXIT_SUCCESS;
}