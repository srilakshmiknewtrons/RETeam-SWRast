#include <windows.h>

#include <vector>
#include <cmath>
#include <algorithm>

#include <fmt/core.h>
#include <glm/glm.hpp>

HWND gWindow = nullptr;

const int WIDTH = 512;
const int HEIGHT = 512;

BITMAPINFO bitmapInfo;
float speed = 3.0f;
struct Vertex
{
    glm::vec2 position;
    glm::vec3 color;
    glm::vec2 direction;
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
            Vertex V1 = { P1, glm::vec3(0.0f, 1.0f, 0.0f) };
            Vertex V2 = { P2, glm::vec3(0.0f, 1.0f, 0.0f) };
            center.color = glm::vec3(0.0f, 1.0f, 0.0f);
            
            fillTriangle(center, V1, V2);// fill inside circle
            
            myLine(P1, P2, glm::vec3(0.0f, 0.0f, 0.0f));// circle boundary
        }
    }
    void drawRectangle(int left, int top, int right, int bottom,
        glm::vec3 fillColor,
        glm::vec3 borderColor)
    {
        Vertex A{ glm::vec2(left,  top),    fillColor };
        Vertex B{ glm::vec2(right, top),    fillColor };
        Vertex C{ glm::vec2(right, bottom), fillColor };
        Vertex D{ glm::vec2(left,  bottom), fillColor };

        // Fill the rectangle
        fillTriangle(A, B, C);
        fillTriangle(A, C, D);

        // Draw the border
        myLine(A.position, B.position, borderColor);
        myLine(B.position, C.position, borderColor);
        myLine(C.position, D.position, borderColor);
        myLine(D.position, A.position, borderColor);
    }
};

void prepareInput(Vertex& center, float& radius)
{
    center.position = glm::vec2(200, 200);
    center.color = glm::vec3(0.0f, 1.0f, 0.0f);

    center.direction = glm::vec2(1.5f, 0.7f);

    radius = 60.0f;
}
void update(Vertex& center, float radius)
{
    const int left = 100;
    const int top = 100;
    const int right = 412;
    const int bottom = 412;

    center.position += center.direction * speed;

    // Left wall
    if (center.position.x - radius <= left)
    {
        center.position.x = left + radius;
        center.direction.x *= -1;
    }
    else if (center.position.x + radius >= right)
    {
        center.position.x = right - radius;
        center.direction.x *= -1;
    }

    if (center.position.y - radius <= top)
    {
        center.position.y = top + radius;
        center.direction.y *= -1;
    }
    else if (center.position.y + radius >= bottom)
    {
        center.position.y = bottom - radius;
        center.direction.y *= -1;
    }
}
void render(Image2D& image, Vertex& center, float radius)
{
    image.drawRectangle(
        100,
        100,
        412,
        412,
        glm::vec3(0.8f, 0.8f, 1.0f),   // fill color
        glm::vec3(1.0f, 0.0f, 0.0f));  // border color

    image.drawCircle(center, radius);
}

void presentation(Image2D& image)
{
    HDC hdc = GetDC(gWindow);

    std::vector<unsigned char> buffer(WIDTH * HEIGHT * 3);

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            glm::vec3 color = image.pixels[y * WIDTH + x];

            int index = ((HEIGHT - 1 - y) * WIDTH + x) * 3;

            buffer[index + 0] = (unsigned char)(color.b * 255.0f);
            buffer[index + 1] = (unsigned char)(color.g * 255.0f);
            buffer[index + 2] = (unsigned char)(color.r * 255.0f);
        }
    }

    StretchDIBits(
        hdc,
        0, 0, WIDTH, HEIGHT,
        0, 0, WIDTH, HEIGHT,
        buffer.data(),
        &bitmapInfo,
        DIB_RGB_COLORS,
        SRCCOPY
    );

    ReleaseDC(gWindow, hdc);
}
    LRESULT CALLBACK WndProc(HWND hwnd,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam)
    {
        switch (msg)
        {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }
    }
    int main()
    {
        HINSTANCE hInstance = GetModuleHandle(NULL);

        // Register window class
        WNDCLASS wc = {};
        wc.lpfnWndProc = WndProc;
        wc.hInstance = hInstance;
        wc.lpszClassName = L"MyWindowClass";

        RegisterClass(&wc);

        // Make the client area exactly WIDTH × HEIGHT
        RECT rect = { 0, 0, WIDTH, HEIGHT };
        AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

        gWindow = CreateWindow(
            L"MyWindowClass",
            L"Circle Animation",
            WS_OVERLAPPEDWINDOW | WS_VISIBLE,
            100,
            100,
            600,   // Window width
            600,   // Window height
            NULL,
            NULL,
            hInstance,
            NULL);
        // Bitmap settings
        bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bitmapInfo.bmiHeader.biWidth = WIDTH;
        bitmapInfo.bmiHeader.biHeight = HEIGHT;
        bitmapInfo.bmiHeader.biPlanes = 1;
        bitmapInfo.bmiHeader.biBitCount = 24;
        bitmapInfo.bmiHeader.biCompression = BI_RGB;

        // Circle data
        Vertex center;
        float radius;

        prepareInput(center, radius);

        MSG msg = {};

        while (msg.message != WM_QUIT)
        {
            while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }

            Image2D image(
                WIDTH,
                HEIGHT,
                glm::vec3(1.0f, 1.0f, 1.0f));

            update(center, radius);

            render(image, center, radius);

            presentation(image);

            Sleep(30);
        }

        return 0;
    }