#include <Windows.h>	//Window class
#include <gl/Gl.h>		//OpenGL Class
#include <math.h>
#include <cstdlib>

#pragma comment (lib, "OpenGL32.lib")

#define WINDOW_TITLE "SNAKE"

const int GRID_SIZE = 21;
const float CELL_SIZE = 2.0f / GRID_SIZE;
const int MOVE_INTERVAL_MS = 150;
const int MAX_SNAKE_LENGTH = GRID_SIZE * GRID_SIZE;

int snakeLength = 3;
int snakeRow[MAX_SNAKE_LENGTH];
int snakeCol[MAX_SNAKE_LENGTH];
int dirRow = 0;
int dirCol = 1;
int movedRow = 0;
int movedCol = 1;
int foodRow = 0;
int foodCol = 0;
bool isGameOver = false;

void foodRandomizer() {
	foodRow = rand() % GRID_SIZE;
	foodCol = rand() % GRID_SIZE;
}

bool isOnSnake(int row, int col, int startIndex) {
	while (startIndex < snakeLength) {
		if (snakeRow[startIndex] == row && snakeCol[startIndex] == col) {
			return true;
		}
		startIndex++;
	}
	return false;
}

void placeFood()
{
	foodRandomizer();
	while (isOnSnake(foodRow, foodCol, 0)) {
		foodRandomizer();
	}
}

void resetGame() {
	// length back to 3
	snakeLength = 3;

	// revert to starting position
	snakeRow[0] = 10;
	snakeRow[1] = 10;
	snakeRow[2] = 10;

	snakeCol[0] = 10;
	snakeCol[1] = 9;
	snakeCol[2] = 8;

	dirRow = 0;
	dirCol = 1;
	movedRow = 0;
	movedCol = 1;

	// game over flag back to false
	isGameOver = false;

	// Reposition the food
	placeFood();
}

LRESULT WINAPI WindowProcedure(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if (wParam == VK_ESCAPE)
			PostQuitMessage(0);
		else if (wParam == VK_LEFT)
		{
			if (movedCol != 1)
			{
				dirRow = 0;
				dirCol = -1;
			}
			else { break; }
		}
		else if (wParam == VK_DOWN)
		{
			if (movedRow != 1)
			{
				dirRow = -1;
				dirCol = 0;
			}
			else { break; }
		}
		else if (wParam == VK_RIGHT)
		{
			if (movedCol != -1)
			{
				dirRow = 0;
				dirCol = 1;
			}
			else { break; }
		}
		else if (wParam == VK_UP)
		{
			if (movedRow != -1)
			{
				dirRow = 1;
				dirCol = 0;
			}
			else { break; }
		}
		else if (wParam == 'R' && isGameOver) 
		{
			isGameOver = false;
			resetGame();
			SetWindowText(hWnd, WINDOW_TITLE);
		}
		break;

	default:
		break;
	}

	return DefWindowProc(hWnd, msg, wParam, lParam);
}

bool initPixelFormat(HDC hdc)
{
	PIXELFORMATDESCRIPTOR pfd;
	ZeroMemory(&pfd, sizeof(PIXELFORMATDESCRIPTOR));

	pfd.cAlphaBits = 8;
	pfd.cColorBits = 32;
	pfd.cDepthBits = 24;
	pfd.cStencilBits = 0;
	pfd.dwFlags = PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;
	pfd.iLayerType = PFD_MAIN_PLANE;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;

	int n = ChoosePixelFormat(hdc, &pfd);
	if (SetPixelFormat(hdc, n, &pfd)) return true;
	else return false;
}

//------------------------------------------------------------------

void drawCell(int row, int col)
{
	float left = -1 + col * CELL_SIZE;
	float bottom = -1 + row * CELL_SIZE;
	float right = left + CELL_SIZE;
	float top = bottom + CELL_SIZE;

	glBegin(GL_QUADS);
	glVertex2f(left, top);
	glVertex2f(right, top);
	glVertex2f(right, bottom);
	glVertex2f(left, bottom);
	glEnd();
}

void drawBoard()
{
	for (int row = 0; row < GRID_SIZE; row++) {
		for (int col = 0; col < GRID_SIZE; col++) {

			if ((row + col) % 2 == 0) {
				glColor3f(0.0f, 1.0f, 0.0f);
			}
			else {
				glColor3f(0.0f, 0.5f, 0.0f);
			}

			drawCell(row, col);
		}
	}
}

void drawFood()
{ 
	glColor3f(0.0f, 0.0f, 1.0f);
	drawCell(foodRow, foodCol);
}

void drawSnake()
{
	if (isGameOver) {
		glColor3f(0.5f, 0.5f, 0.5f);
	}
	else {
		glColor3f(1.0f, 0.0f, 0.0f);
	}

	for (int i = 0; i < snakeLength; i++) {
		drawCell(snakeRow[i], snakeCol[i]);
	}
	
}

void display()
{
	glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	drawBoard();
	drawSnake();
	drawFood();
}

//------------------------------------------------------------------

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) 
{
	srand(GetTickCount());
	WNDCLASSEX wc;
	ZeroMemory(&wc, sizeof(WNDCLASSEX));

	wc.cbSize = sizeof(WNDCLASSEX);
	wc.hInstance = GetModuleHandle(NULL);
	wc.lpfnWndProc = WindowProcedure;
	wc.lpszClassName = WINDOW_TITLE;
	wc.style = CS_HREDRAW | CS_VREDRAW;

	if (!RegisterClassEx(&wc)) return false;

	HWND hWnd = CreateWindow(WINDOW_TITLE, WINDOW_TITLE, WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, 800, 800,
		NULL, NULL, wc.hInstance, NULL);

	HDC hdc = GetDC(hWnd);
	initPixelFormat(hdc);
	HGLRC hglrc = wglCreateContext(hdc);
	if (!wglMakeCurrent(hdc, hglrc)) return false;

	ShowWindow(hWnd, nCmdShow);

	MSG msg;
	ZeroMemory(&msg, sizeof(msg));

	DWORD lastChanged = GetTickCount();

	snakeRow[0] = 10;
	snakeRow[1] = 10;
	snakeRow[2] = 10;

	snakeCol[0] = 10;
	snakeCol[1] = 9;
	snakeCol[2] = 8;

	resetGame();

	while (true)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT) break;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		DWORD now = GetTickCount();
		if (now - lastChanged >= MOVE_INTERVAL_MS && !isGameOver) {

			// Move Body
			for (int i = snakeLength - 1; i > 0; i--) {
				snakeRow[i] = snakeRow[i - 1];
				snakeCol[i] = snakeCol[i - 1];
			}

			snakeRow[0] += dirRow;
			snakeCol[0] += dirCol;
			movedRow = dirRow;
			movedCol = dirCol;

			if (snakeRow[0] == GRID_SIZE) snakeRow[0] = 0;
			if (snakeCol[0] == GRID_SIZE) snakeCol[0] = 0;
			if (snakeRow[0] < 0) snakeRow[0] = GRID_SIZE - 1;
			if (snakeCol[0] < 0) snakeCol[0] = GRID_SIZE - 1;

			if (isOnSnake(snakeRow[0], snakeCol[0], 1)) {
				isGameOver = true;
				SetWindowText(hWnd, "Game Over - Press R");
			}
			// Eat food
			else if (snakeRow[0] == foodRow && snakeCol[0] == foodCol) {
				snakeLength++;
				snakeRow[snakeLength - 1] = snakeRow[snakeLength - 2];
				snakeCol[snakeLength - 1] = snakeCol[snakeLength - 2];
				placeFood();
			}

			lastChanged = now;
		}

		display();
		SwapBuffers(hdc);
	}

	UnregisterClass(WINDOW_TITLE, wc.hInstance);
	return true;
}
//---------------------------------------------------------------------------