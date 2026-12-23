
#include "Render.h"

int currentCodeIndex = 0;
int progress = 0;

std::vector<uint32_t> frameBuffer(WIDTH* HEIGHT, 0);

void BlendPixel(int x, int y, uint32_t color, float alpha)
{
	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || alpha < 0.0f)
	{
		return;
	}
	if (alpha > 1.0f)
	{
		alpha = 1.0f;
	}

	uint32_t destination = frameBuffer[y * WIDTH + x];

	int sourceR = (color >> 16) & 0xFF;
	int sourceG = (color >> 8) & 0xFF;
	int sourceB = color & 0xFF;

	int destinationR = (destination >> 16) & 0xFF;
	int destinationG = (destination >> 8) & 0xFF;
	int destinationB = destination & 0xFF;

	int R = (int)std::round(destinationR + (sourceR - destinationR) * alpha);
	int G = (int)std::round(destinationG + (sourceG - destinationG) * alpha);
	int B = (int)std::round(destinationB + (sourceB - destinationB) * alpha);

	frameBuffer[y * WIDTH + x] = ((uint32_t)R << 16) | ((uint32_t)G << 8) | (uint32_t)B;
}

void ClearBackground(uint32_t color)
{
	std::fill(frameBuffer.begin(), frameBuffer.end(), color);
}

void FillRect(int x, int y, int width, int height, uint32_t color)
{
	int x0 = std::max(0, x);
	int y0 = std::max(0, y);
	int x1 = std::min(WIDTH, x + width);
	int y1 = std::min(HEIGHT, y + height);
	for (int i = y0; i < y1; i++)
	{
		for (int j = x0; j < x1; j++)
		{
			frameBuffer[i * WIDTH + j] = color;
		}
	}
}

void DrawTextCPU(const std::wstring& text, int x, int y, int pixelHeight, int weight, uint32_t color)
{
	const int superSample = 8;
	HDC deviceContext = CreateCompatibleDC(NULL);
	HFONT font = CreateFontW
	(
		-pixelHeight * superSample, 0, 0, 0, weight,
		FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		L"Microsoft YaHei"
	);
	HFONT old = (HFONT)SelectObject(deviceContext, font);

	MAT2 matrix2 =
	{
		{0,1},{0,0},
		{0,0},{0,1},
	};
	int penX = x * superSample;
	int originY = y * superSample;

	for (const auto& ch : text)
	{
		GLYPHMETRICS gm{};
		DWORD size = GetGlyphOutlineW(deviceContext, ch, GGO_BITMAP, &gm, 0, NULL, &matrix2);
		if (size == GDI_ERROR)
		{
			continue;
		}
		if (size > 0 && gm.gmBlackBoxX > 0 && gm.gmBlackBoxY > 0)
		{
			std::vector<uint8_t> buffer(size);
			GetGlyphOutlineW(deviceContext, ch, GGO_BITMAP, &gm, size, buffer.data(), &matrix2);

			int topX = penX + gm.gmptGlyphOrigin.x;
			int topY = originY - gm.gmptGlyphOrigin.y;

			int destinationX0 = floorDiv(topX, superSample);
			int destinationY0 = floorDiv(topY, superSample);
			int destinationW = (topX - destinationX0 * superSample + gm.gmBlackBoxX + superSample - 1) / superSample;
			int destinationH = (topY - destinationY0 * superSample + gm.gmBlackBoxY + superSample - 1) / superSample;

			std::vector<uint8_t> coverage(destinationW * destinationH, 0);

			int stride = ((gm.gmBlackBoxX + 31) / 32) * 4;

			for (int i = 0; i < gm.gmBlackBoxY; i++)
			{
				for (int j = 0; j < gm.gmBlackBoxX; j++)
				{
					uint8_t byte = buffer[i * stride + (j >> 3)];
					int bit = (byte >> (7 - (j & 7))) & 1;
					if (bit)
					{
						int tx = floorDiv(topX + j, superSample) - destinationX0;
						int ty = floorDiv(topY + i, superSample) - destinationY0;
						if (tx >= 0 && tx < destinationW && ty >= 0 && ty < destinationH)
						{
							coverage[ty * destinationW + tx]++;
						}
					}
				}
			}

			float inverse = 1.0f / (float)(superSample * superSample);
			for (int i = 0; i < destinationH; i++)
			{
				for (int j = 0; j < destinationW; j++)
				{
					uint8_t c = coverage[i * destinationW + j];
					if (c > 0)
					{
						BlendPixel(destinationX0 + j, destinationY0 + i, color, c * inverse);
					}
				}
			}
		}
		penX += gm.gmCellIncX;
	}

	SelectObject(deviceContext, old);
	DeleteObject(font);
	DeleteDC(deviceContext);
}

void DrawQRCode(int x, int y, int size)
{
	const int n = 25;
	const int quiet = 2;
	const int totalModules = n + quiet * 2;
	const float modSize = (float)size / totalModules;

	FillRect(x, y, size, size, WHITE);

	for (int r = 0; r < n; r++)
	{
		for (int c = 0; c < n; c++)
		{
			bool colored = qrCell[r][c];

			if (colored)
			{
				int px = x + (int)round((c + quiet) * modSize);
				int py = y + (int)round((r + quiet) * modSize);
				int pw = (int)round((c + 1 + quiet) * modSize) - (int)round((c + quiet) * modSize);
				int ph = (int)round((r + 1 + quiet) * modSize) - (int)round((r + quiet) * modSize);
				FillRect(px, py, pw, ph, BLUE);
			}
		}
	}
}