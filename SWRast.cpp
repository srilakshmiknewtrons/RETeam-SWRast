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
        if (x >= 0 && x < width &&
            y >= 0 && y < height)
        {
            img[(int)y * width + (int)x] = glm::vec3(1.0f, 0.0f, 0.0f);
        }

        x += xIncrement;
        y += yIncrement;
    }
}

void DrawTriangle(std::vector<glm::vec3>& img,
    int width,
    int height,
    glm::vec2 A,
    glm::vec2 B,
    glm::vec2 C)
{
    DrawLine(img, width, height, A, B);
    DrawLine(img, width, height, B, C);
    DrawLine(img, width, height, C, A);
}

float TriangleArea(const glm::vec2& A,
    const glm::vec2& B,
    const glm::vec2& C)
{
    return std::abs(
        A.x * (B.y - C.y) +
        B.x * (C.y - A.y) +
        C.x * (A.y - B.y)
    ) * 0.5f;
}

bool IsPointInsideTriangle(glm::vec2 P, glm::vec2 A, glm::vec2 B, glm::vec2 C, float totalArea)
{
    float alpha = TriangleArea(B, C, P) / totalArea;
    float beta = TriangleArea(C, A, P) / totalArea;
    float gamma = TriangleArea(A, B, P) / totalArea;
    return std::abs(alpha + beta + gamma - 1.0f) < 0.001f;
}
void FillTriangle(std::vector<glm::vec3>& img, int width, int height, glm::vec2 A, glm::vec2 B, glm::vec2 C)
{
    // Bounding Box
    int minX = std::min({ (int)A.x, (int)B.x, (int)C.x });
    int maxX = std::max({ (int)A.x, (int)B.x, (int)C.x });

    int minY = std::min({ (int)A.y, (int)B.y, (int)C.y });
    int maxY = std::max({ (int)A.y, (int)B.y, (int)C.y });
    // Compute total triangle area only once
    float totalArea = TriangleArea(A, B, C);
    if (totalArea == 0.0f)
        return;
    for (int y = minY; y <= maxY; y++)
    {
        for (int x = minX; x <= maxX; x++)
        {
            glm::vec2 P(x, y);
            if (IsPointInsideTriangle(P, A, B, C, totalArea))
            {
                img[y * width + x] = glm::vec3(0.0f, 0.0f, 0.8f);
            }
        }
    }
}
const float PI = 3.14159265359f;
void FillCircle(std::vector<glm::vec3>& img,int width,int height,glm::vec2 center,float radius)
{
    const int segments = 32;
    std::vector<glm::vec2> vertices;
    float angleStep = (2.0f * PI) / segments;
    // Generate 32 points on the circle
    for (int i = 0; i < segments; i++)
    {
        float angle = i * angleStep;
        float x = center.x + radius * cos(angle);
        float y = center.y + radius * sin(angle);
        vertices.push_back(glm::vec2(x, y));
    }
    for (int i = 0; i < segments; i++)
    {
        DrawLine(img,width,height,vertices[i],vertices[(i + 1) % segments]);
    }
    for (int i = 0; i < segments; i++)
    {
        FillTriangle(img,width,height,center,vertices[i],vertices[(i + 1) % segments]);
    }
}
int main()
{
    int width = 512;
    int height = 512;
    std::vector<glm::vec3> img =createImage(width, height, glm::vec3(0.0f, 0.5f, 0.0f));
    glm::vec2 center(256, 256);
    float radius = 150.0f;
    FillCircle(img,width,height,center,radius);
    writeBMP(img, width, height, "circle.bmp");
    fmt::print("Circle Drawn Successfully!\n");
    return EXIT_SUCCESS;
}