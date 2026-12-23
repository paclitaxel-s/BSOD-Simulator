
#include "Content.h"

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
	int screenW = GetSystemMetrics(SM_CXSCREEN);
	int screenH = GetSystemMetrics(SM_CYSCREEN);

	currentCodeIndex = IntRandom(0, stopCodes.size() - 1);

	RenderBSOD(0);

	WNDCLASSW wc{};
	wc.lpfnWndProc = WindowProcedure;
	wc.hInstance = hInstance;
	wc.hCursor = NULL;
	wc.lpszClassName = L"SoftBSODClass";
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	RegisterClassW(&wc);

	HWND window = CreateWindowExW
	(
		WS_EX_TOPMOST,
		L"SoftBSODClass", L"BSOD",
		WS_POPUP | WS_VISIBLE,
		0, 0, screenW, screenH,
		NULL, NULL, hInstance, NULL);

	ShowWindow(window, SW_SHOW);
	UpdateWindow(window);

	SetTimer(window, 1, 50, NULL);

	MSG message{};
	while (GetMessageW(&message, NULL, 0, 0))
	{
		TranslateMessage(&message);
		DispatchMessageW(&message);
	}
}