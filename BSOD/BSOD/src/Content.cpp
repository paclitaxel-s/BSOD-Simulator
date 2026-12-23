
#include "Content.h"

void RenderBSOD(int progress)
{
	ClearBackground(BLUE);
	DrawTextCPU(L":(", 155, 240, 200, FW_NORMAL, WHITE);
	DrawTextCPU(L"你的设备遇到问题，需要重启。", 155, 325, 35, FW_NORMAL, WHITE);
	DrawTextCPU(L"我们只收集某些错误信息，然后为你重新启动。", 155, 392, 35, FW_NORMAL, WHITE);
	std::wstring text = std::to_wstring(progress) + L"% 完成";
	DrawTextCPU(text, 155, 470, 30, FW_NORMAL, WHITE);

	DrawQRCode(160, 528, 240);
	DrawTextCPU(L"有关此问题的详细信息和可能的解决方法，请访问", 415, 545, 22, FW_SEMIBOLD, WHITE);
	DrawTextCPU(L"https://www.windows.com/stopcode", 415, 582, 22, FW_SEMIBOLD, WHITE);
	DrawTextCPU(L"如果致电支持人员，请向他们提供以下信息:", 415, 635, 18, FW_NORMAL, WHITE);
	std::wstring stopLine = L"终止代码: " + stopCodes[currentCodeIndex];
	DrawTextCPU(stopLine, 415, 665, 18, FW_NORMAL, WHITE);
}

LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_PAINT:
	{
		PAINTSTRUCT paintStruct{};
		HDC deviceContext = BeginPaint(window, &paintStruct);
		RECT rect{};
		GetClientRect(window, &rect);
		BITMAPINFO bmi{};
		bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		bmi.bmiHeader.biWidth = WIDTH;
		bmi.bmiHeader.biHeight = -HEIGHT;
		bmi.bmiHeader.biPlanes = 1;
		bmi.bmiHeader.biBitCount = 32;
		bmi.bmiHeader.biCompression = BI_RGB;
		StretchDIBits(deviceContext, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
			0, 0, WIDTH, HEIGHT, frameBuffer.data(), &bmi, DIB_RGB_COLORS, SRCCOPY);
		EndPaint(window, &paintStruct);
		return 0;
	}
	case WM_SETCURSOR:
	{
		SetCursor(NULL);
		return TRUE;
	}
	case WM_TIMER:
	{
		if (progress < 100)
		{
			progress++;
			RenderBSOD(progress);
			InvalidateRect(window, NULL, FALSE);

			if (progress == 100)
			{
				KillTimer(window, 1);
				//system("C:\\Windows\\System32\\shutdown /r /t 0 /f");
			}
		}
		return 0;
	}
	case WM_KEYDOWN:
	{
		if (wParam == VK_ESCAPE)
		{
			PostQuitMessage(0);
		}
		return 0;
	}
	case WM_DESTROY:
	{
		KillTimer(window, 1);
		PostQuitMessage(0);
		return 0;
	}
	}
	return DefWindowProcW(window, message, wParam, lParam);
}