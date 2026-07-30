#include <windows.h>
#include <vector>
#include <cmath>
#include <algorithm>
#include <glm/glm.hpp>

HWND gWindow = nullptr;
const int WIDTH = 512;
const int HEIGHT = 512;
BITMAPINFO bitmapInfo;
const float PI = 3.14159265359f;

// --- YOUR DRAWING FUNCTIONS ---

void DrawLine(std::vector<glm::vec3>& img, int width, int height, glm::vec2 start, glm::vec2 end)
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
            img[(int)y * width + (int)x] = glm::vec3(1.0f, 0.0f, 0.0f);
        }
        x += xIncrement;
        y += yIncrement;
    }
}

float TriangleArea(const glm::vec2& A, const glm::vec2& B, const glm::vec2& C)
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
    int minX = std::min({ (int)A.x, (int)B.x, (int)C.x });
    int maxX = std::max({ (int)A.x, (int)B.x, (int)C.x });

    int minY = std::min({ (int)A.y, (int)B.y, (int)C.y });
    int maxY = std::max({ (int)A.y, (int)B.y, (int)C.y });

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

void FillCircle(std::vector<glm::vec3>& img, int width, int height, glm::vec2 center, float radius)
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
        DrawLine(img, width, height, vertices[i], vertices[(i + 1) % segments]);
        FillTriangle(img, width, height, center, vertices[i], vertices[(i + 1) % segments]);
    }
}
void prepareInput(glm::vec2& center, float& radius)
{
    center = glm::vec2(256.0f, 256.0f);
    radius = 150.0f;
}
void render(std::vector<glm::vec3>& img,
    glm::vec2 center,
    float radius)
{
    std::fill(img.begin(), img.end(),
        glm::vec3(0.0f, 0.5f, 0.0f));

    FillCircle(img,
        WIDTH,
        HEIGHT,
        center,
        radius);
}
void presentation(std::vector<glm::vec3>& img,
    std::vector<unsigned char>& buffer)
{
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            glm::vec3 color = img[y * WIDTH + x];

            int index = ((HEIGHT - 1 - y) * WIDTH + x) * 3;

            buffer[index + 0] = (unsigned char)(glm::clamp(color.b, 0.0f, 1.0f) * 255);
            buffer[index + 1] = (unsigned char)(glm::clamp(color.g, 0.0f, 1.0f) * 255);
            buffer[index + 2] = (unsigned char)(glm::clamp(color.r, 0.0f, 1.0f) * 255);
        }
    }

    HDC hdc = GetDC(gWindow);

    StretchDIBits(
        hdc,
        0, 0,
        WIDTH, HEIGHT,
        0, 0,
        WIDTH, HEIGHT,
        buffer.data(),
        &bitmapInfo,
        DIB_RGB_COLORS,
        SRCCOPY);

    ReleaseDC(gWindow, hdc);
}

// --- WIN32 WINDOW & PRESENTATION ---

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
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
    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"MyWindowClass";
    RegisterClass(&wc);

    RECT rect = { 0,0,WIDTH,HEIGHT };
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

    gWindow = CreateWindow(
        L"MyWindowClass",
        L"Static Circle",
        WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_VISIBLE,
        100,
        100,
        rect.right - rect.left,
        rect.bottom - rect.top,
        NULL,
        NULL,
        hInstance,
        NULL);

    bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bitmapInfo.bmiHeader.biWidth = WIDTH;
    bitmapInfo.bmiHeader.biHeight = HEIGHT;
    bitmapInfo.bmiHeader.biPlanes = 1;
    bitmapInfo.bmiHeader.biBitCount = 24;
    bitmapInfo.bmiHeader.biCompression = BI_RGB;

    std::vector<glm::vec3> img(WIDTH * HEIGHT);
    std::vector<unsigned char> buffer(WIDTH * HEIGHT * 3);

    glm::vec2 center;
    float radius;

    prepareInput(center, radius);

    // Windows Message Loop
    MSG msg = {};

    while (msg.message != WM_QUIT)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            // Draw the circle into the image
            render(img, center, radius);

            // Display the image in the window
            presentation(img, buffer);

            Sleep(30);
        }
    }
    return 0;
}