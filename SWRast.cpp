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
void    DrawLine(std::vector<glm::vec3>& img, int width, int height, glm::vec2 origin, glm::vec2 direction, float distance)
{
    //represents the size of rect  , if want we can change size of the rect by /2, /3,/4 


    //magnitude caluculation
    float magnitude = sqrt(direction.x * direction.x + direction.y * direction.y);

    //unit vector

    glm::vec2 unit;
    unit.x = direction.x / magnitude;
    unit.y = direction.y / magnitude;

    //End point
    glm::vec2 end;
    end.x = origin.x + (unit.x * distance);
    end.y = origin.y + (unit.y * distance);


    //steps to draw line
    float dx = end.x - origin.x;
    float dy = end.y - origin.y;


    //it gives the max steps needed
    int steps = (int)std::max(std::abs(dx), std::abs(dy));

    float xincrement = dx / steps; // calculates how much to move in x direction 
    float yincrement = dy / steps; // calculates how much to move in y direction

    float x = origin.x;
    float y = origin.y;


    for (int i = 0; i <= steps; i++) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            img[(int)y * width + (int)x] = glm::vec3(1.0, 1.0, 1.0); // Set pixel color to white

        }
        x += xincrement;
        y += yincrement;
    }
}
int main()
{
    int height = 512;
    int width = 512;
    std::vector<glm::vec3> img = createImage(512, 512, glm::vec3(1.0, 0.2, 0.3));


    DrawLine(img, width, height, glm::vec2(300, 100), glm::vec2(-2, 5), 180);

    DrawLine(img, width, height, glm::vec2(200, 400), glm::vec2(6, 2), 120);

    DrawLine(img, width, height, glm::vec2(298, 500), glm::vec2(4, -3), 220);

    DrawLine(img, width, height, glm::vec2(290, 390), glm::vec2(-3, -4), 90);

    writeBMP(img, 512, 512, "test.bmp");
    fmt::print("Akhi");
    return EXIT_SUCCESS;
}