#include <windows.h>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cfloat>
#include <glm/glm.hpp>

HWND gWindow = nullptr;
const int WIDTH = 512;
const int HEIGHT = 512;
BITMAPINFO bitmapInfo;


struct Vertex
{
    glm::vec2 position;
    glm::vec3 color;
    float depth;
};
std::vector<Vertex> vertexBuffer;
std::vector<unsigned int> indexBuffer;
std::vector<float> depthBuffer;
// --- YOUR DRAWING FUNCTIONS ---

/* void DrawLine(std::vector<glm::vec3>& img, int width, int height, glm::vec2 start, glm::vec2 end)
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
*/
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

void FillTriangle(std::vector<glm::vec3>& img,std::vector<float>& depthBuffer,int width,int height,const Vertex& A,const Vertex& B,const Vertex& C)
{
    int minX = std::max(0, (int)std::min({ A.position.x, B.position.x, C.position.x }));
    int maxX = std::min(width - 1, (int)std::max({ A.position.x, B.position.x, C.position.x }));

    int minY = std::max(0, (int)std::min({ A.position.y, B.position.y, C.position.y }));
    int maxY = std::min(height - 1, (int)std::max({ A.position.y, B.position.y, C.position.y }));
    float totalArea =TriangleArea(A.position,B.position,C.position);
    if (totalArea == 0.0f)
        return;
    for (int y = minY; y <= maxY; y++)
    {
        for (int x = minX; x <= maxX; x++)
        {
            glm::vec2 P(x, y);

            if (IsPointInsideTriangle(P,A.position,B.position,C.position,totalArea))
            {
                int index = y * width + x;

                // Depth test
                float depth =(A.depth + B.depth + C.depth) / 3.0f;
                if (depth < depthBuffer[index])
                {
                    depthBuffer[index] = depth;
                    // Use triangle color
                    img[index] =(A.color + B.color + C.color) / 3.0f;
                }
            }
        }
    }
}

void DrawTriangles(std::vector<glm::vec3>& img,std::vector<float>& depthBuffer,int width,int height)
{
    for (size_t i = 0; i < indexBuffer.size(); i += 3)
    {
        FillTriangle(img,depthBuffer,width,height,vertexBuffer[indexBuffer[i]],vertexBuffer[indexBuffer[i + 1]],vertexBuffer[indexBuffer[i + 2]]);
    }
}
/*void FillCircle(std::vector<glm::vec3>& img, int width, int height, glm::vec2 center, float radius)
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
*/
void AddRectangle(float x, float y, glm::vec3 color, float depth)
{
    int start = (int)vertexBuffer.size();

    vertexBuffer.push_back({ {x, y}, color, depth });
    vertexBuffer.push_back({ {x + 180, y}, color, depth });
    vertexBuffer.push_back({ {x, y + 120}, color, depth });
    vertexBuffer.push_back({ {x + 180, y + 120}, color, depth });

    indexBuffer.push_back(start);
    indexBuffer.push_back(start + 1);
    indexBuffer.push_back(start + 2);

    indexBuffer.push_back(start + 1);
    indexBuffer.push_back(start + 3);
    indexBuffer.push_back(start + 2);
}
void prepareInput(glm::vec2& center, float& radius)
{
    AddRectangle(60, 60, { 1, 0, 0 }, 4);
    AddRectangle(120, 120, { 0, 0, 1 }, 3);
    AddRectangle(180, 180, { 0, 1, 0 }, 2);
    AddRectangle(250, 250, { 0.5f, 0, 1 }, 1);

    center = glm::vec2(256.0f, 256.0f);
    radius = 150.0f;
}
void render(std::vector<glm::vec3>& img, std::vector<float>& depthBuffer)
{
    std::fill(img.begin(), img.end(),
        glm::vec3(0.0f, 0.5f, 0.0f));

    std::fill(
        depthBuffer.begin(),
        depthBuffer.end(),
        FLT_MAX);
    DrawTriangles(img,depthBuffer,WIDTH,HEIGHT);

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
    std::vector<float> depthBuffer(
        WIDTH * HEIGHT);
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
            render(img,depthBuffer);

            // Display the image in the window
            presentation(img, buffer);

            Sleep(30);
        }
    }
    return 0;
}