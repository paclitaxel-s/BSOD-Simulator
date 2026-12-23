#ifndef Render_h
#define Render_h

#define NOMINMAX

#include "StopCode.h"
#include "QRCode.h"
#include "Tool.h"
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstdint>

extern int currentCodeIndex;
extern int progress;

constexpr int WIDTH = 1600;
constexpr int HEIGHT = 1000;
extern std::vector<uint32_t> frameBuffer;

constexpr uint32_t BLUE = 0x0078D7;
constexpr uint32_t WHITE = 0xFFFFFF;

void BlendPixel(int x, int y, uint32_t color, float alpha);
void ClearBackground(uint32_t color);
void FillRect(int x, int y, int width, int height, uint32_t color);
void DrawTextCPU(const std::wstring& text, int x, int y, int pixelHeight, int weight, uint32_t color);
void DrawQRCode(int x, int y, int size);

#endif // !Render_h