#include <vector>
#include <fstream>
#include <cmath>
#include <algorithm>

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
            int index = (y * width + x) * 3;

            data[index] = (unsigned char)(glm::clamp(pixel.r, 0.0f, 1.0f) * 255.0f);
            data[index + 1] = (unsigned char)(glm::clamp(pixel.g, 0.0f, 1.0f) * 255.0f);
            data[index + 2] = (unsigned char)(glm::clamp(pixel.b, 0.0f, 1.0f) * 255.0f);
        }
    }

    stbi_write_bmp(filename, width, height, 3, data.data());
}

struct Vertex
{
    glm::vec2 position;
    glm::vec3 color;
};

struct Image2D
{
    std::vector<glm::vec3> pixels;
    int width, height;

    Image2D(int w, int h, glm::vec3 color)
    {
        width = w;
        height = h;
        pixels = std::vector<glm::vec3>(w * h, color);
    }

    void setPixel(int x, int y, glm::vec3 color)
    {
        if (x >= 0 && x < width && y >= 0 && y < height)
        {
            pixels[y * width + x] = color;
        }
    }

    void myLine(glm::vec2 p1, glm::vec2 p2, glm::vec3 color)
    {
        glm::vec2 direction = p2 - p1;

        float length = std::sqrt(direction.x * direction.x +
            direction.y * direction.y);

        glm::vec2 unitDirection = direction / length;

        for (float t = 0; t <= length; t += 1.0f)
        {
            glm::vec2 point = p1 + unitDirection * t;

            setPixel(
                static_cast<int>(point.x),
                static_cast<int>(point.y),
                color);

        }
    }
    void drawCircle(Vertex center, float radius)
    {
        int segments = 36;

        for (int i = 0; i < segments; i++)
        {
            float angle1 = (2.0f * 3.14159265f * i) / segments;
            float angle2 = (2.0f * 3.14159265f * (i + 1)) / segments;

            glm::vec2 P1(
                center.position.x + radius * cos(angle1), //256+120*0
                center.position.y + radius * sin(angle1));

            glm::vec2 P2(
                center.position.x + radius * cos(angle2),
                center.position.y + radius * sin(angle2));
            Vertex V1 =
            {
                P1,
                center.color
            };

            Vertex V2 =
            {
                P2,
                center.color
            };

            // Create fill vertices with yellow color
            Vertex fillCenter =
            {
                center.position,
                glm::vec3(1.0f, 1.0f, 0.0f)   // Yellow
            };

            Vertex fillV1 =
            {
                P1,
                glm::vec3(1.0f, 1.0f, 0.0f)
            };

            Vertex fillV2 =
            {
                P2,
                glm::vec3(1.0f, 1.0f, 0.0f)
            };

            // Fill the circle
            fillTriangle(fillCenter, fillV1, fillV2);

            // Draw red outline
            myLine(P1, P2, glm::vec3(1.0f, 0.0f, 0.0f));
        }
    } 
    bool isPointInside(glm::vec2 A, glm::vec2 B, glm::vec2 C, glm::vec2 P, float& a1, float& a2, float& a3)
    {
        float area = (B.y - C.y) * (A.x - C.x) + (C.x - B.x) * (A.y - C.y);

        a1 = ((B.y - C.y) * (P.x - C.x) + (C.x - B.x) * (P.y - C.y)) / area;
        a2 = ((C.y - A.y) * (P.x - C.x) + (A.x - C.x) * (P.y - C.y)) / area;

        a3 = 1.0f - a1 - a2;
        return (a1 >= 0.0f && a2 >= 0.0f && a3 >= 0.0f && a1 <= 1.0f && a2 <= 1.0f && a3 <= 1.0f);
    }
    void fillTriangle(Vertex A, Vertex B, Vertex C)
    {
        int minX = std::min({ (int)A.position.x,(int)B.position.x,(int)C.position.x });
        int maxX = std::max({ (int)A.position.x,(int)B.position.x,(int)C.position.x });
        int minY = std::min({ (int)A.position.y,(int)B.position.y,(int)C.position.y });
        int maxY = std::max({ (int)A.position.y,(int)B.position.y,(int)C.position.y });

        for (int y = minY; y <= maxY; ++y)
        {
            for (int x = minX; x <= maxX; ++x)
            {
                glm::vec2 P(x, y);

                float a1, a2, a3;
                if (isPointInside(A.position, B.position, C.position, P, a1, a2, a3))
                {
                    glm::vec3 pixelColor = A.color * a1 + B.color * a2 + C.color * a3;

                    setPixel(x, y, pixelColor);
                }

            }
        }
    }
};
int main()
{
    int width = 512;
    int height = 512;

    Image2D image(width, height, glm::vec3(1.0f, 1.0f, 1.0f));

    Vertex center =
    {
        glm::vec2(256,256),
        glm::vec3(1.0f,0.0f,0.0f)
    };
    image.drawCircle(center, 120.0f);

    writeBMP(image.pixels, width, height, "test.bmp");

    return EXIT_SUCCESS;
}