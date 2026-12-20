#include <Windows.h>	//Window class
#include <gl/Gl.h>		//OpenGL Class
#include <gl/GLU.h>
#include <stdio.h>
#include <math.h>
#include <cstdlib>
#include <cstring>
#include <mmsystem.h>                 // must be below Windows.h
#pragma comment (lib, "winmm.lib")    // the Windows sound library

#pragma comment (lib, "OpenGL32.lib")
#pragma comment (lib, "GLU32.lib")

#define WINDOW_TITLE "SNAKE"

const int TOTAL_CELL = 23;
const int BOARD_OFFSET_ROW = 0;
const int BOARD_OFFSET_COL = 1;
const int GRID_SIZE = 21;
const float CELL_SIZE = 2.0f / TOTAL_CELL;
const int MOVE_INTERVAL_MS = 150;
const int MAX_SNAKE_LENGTH = GRID_SIZE * GRID_SIZE;
const int START_LENGTH = 3;
const int FOOD_QTY = 22;

GLuint textSnakeHead = 0;
GLuint textSnakeBody = 0;
GLuint textSnakeTail = 0;
GLuint textFood = 0;
GLuint fontList = 0;
bool textureLoaded = false;

int snakeLength = START_LENGTH;
int snakeRow[MAX_SNAKE_LENGTH];
int snakeCol[MAX_SNAKE_LENGTH];
int dirRow = 0;
int dirCol = 1;
int movedRow = 0;
int movedCol = 1;
int foodX = 0;
int foodY = 0;
int foodRow[FOOD_QTY];
int foodCol[FOOD_QTY];
int score = 0;
bool isGameOver = false;

void foodRandomizer() {
	foodX = rand() % GRID_SIZE;
	foodY = rand() % GRID_SIZE;
}

bool isOnSnake(int row, int col, int startIndex, int endIndex) {
	while (startIndex < endIndex) {
		if (snakeRow[startIndex] == row && snakeCol[startIndex] == col) {
			return true;
		}
		startIndex++;
	}
	return false;
}

bool isCrashed(int row, int col) {
	if (row < 0 || col < 0 || row >= GRID_SIZE || col >= GRID_SIZE) return true;

	return isOnSnake(row, col, 1, snakeLength - 1);
}

int findFood(int row, int col) {
	for (int i = 0; i < FOOD_QTY; i++) {
		if (foodRow[i] == row && foodCol[i] == col) {
			return i;
		}
	}
	return -1;
}

void placeFood(int index)
{
	foodRandomizer();
	while (isOnSnake(foodX, foodY, 0, snakeLength) || findFood(foodX, foodY) != -1) {
		foodRandomizer();
	}
	foodRow[index] = foodX;
	foodCol[index] = foodY;
}

void resetGame() {
	// length back to 3
	snakeLength = START_LENGTH;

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
	score = 0;

	// Reposition the food
	for (int i = 0; i < FOOD_QTY; i++) {
		placeFood(i);
	}
}

//----------------------------------------------------------------------------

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

//----------------------------------------------------------------------------
//BMP Structures
//----------------------------------------------------------------------------
#pragma pack(push, 1)
struct BMPFILEHEADER
{
	unsigned short bfType;
	unsigned int   bfSize;
	unsigned short bfReserved1;
	unsigned short bfReserved2;
	unsigned int   bfOffBits;
};

struct BMPINFOHEADER
{
	unsigned int   biSize;
	int            biWidth;
	int            biHeight;
	unsigned short biPlanes;
	unsigned short biBitCount;
	unsigned int   biCompression;
	unsigned int   biSizeImage;
	int            biXPelsPerMeter;
	int            biYPelsPerMeter;
	unsigned int   biClrUsed;
	unsigned int   biClrImportant;
};
#pragma pack(pop)

//----------------------------------------------------------------------------
//BMP LOADER
//----------------------------------------------------------------------------

bool loadBMPTexture(const char* filename, GLuint& textureID)
{
	FILE* file;
	fopen_s(&file, filename, "rb");

	if (!file) {
		MessageBoxA(NULL, filename, "Cannot open file", MB_OK);
		return false;
	}

	BMPFILEHEADER fileHeader;
	BMPINFOHEADER infoHeader;

	fread(&fileHeader, sizeof(BMPFILEHEADER), 1, file);
	fread(&infoHeader, sizeof(BMPINFOHEADER), 1, file);

	if (fileHeader.bfType != 0x4D42) {
		fclose(file);
		MessageBoxA(NULL, filename, "Not a valid BMP file", MB_OK);
		return false;
	}


	if (infoHeader.biBitCount != 32) {
		fclose(file);
		MessageBoxA(NULL, filename, "Only 32-bit BMP supported", MB_OK);
		return false;
	}

	if (infoHeader.biCompression != 0) {
		fclose(file);
		MessageBoxA(NULL, filename, "Compressed BMP not supported", MB_OK);
		return false;
	}

	int width = infoHeader.biWidth;
	int height = infoHeader.biHeight;
	int rowPadded = width * 4;
	int dataSize = rowPadded * height;

	unsigned char* data = new unsigned char[dataSize];

	fseek(file, fileHeader.bfOffBits, SEEK_SET);
	fread(data, 1, dataSize, file);
	fclose(file);

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			int index = y * rowPadded + x * 4;
			unsigned char temp = data[index];
			data[index] = data[index + 2];
			data[index + 2] = temp;
		}
	}

	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
		GL_RGBA, GL_UNSIGNED_BYTE, data);

	delete[] data;
	return true;
}

//----------------------------------------------------------------------------

void initTexture()
{
	if (!textureLoaded)
	{
		bool ok1 = loadBMPTexture("snakeHead.bmp", textSnakeHead);
		bool ok2 = loadBMPTexture("snakeBody.bmp", textSnakeBody);
		bool ok3 = loadBMPTexture("snakeTail.bmp", textSnakeTail);
		bool ok4 = loadBMPTexture("food.bmp", textFood);

		if (ok1 && ok2 && ok3 && ok4) {
			textureLoaded = true;
		}
	}
}

void initFont(HDC hdc) 
{
	HFONT font = CreateFont(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
		ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Arial");

	HGDIOBJ oldFont = SelectObject(hdc, font);   // use our font
	fontList = glGenLists(128);                  // reserve 128 empty stamps
	wglUseFontBitmaps(hdc, 0, 128, fontList);    // fill them with letters
	SelectObject(hdc, oldFont);                  // put the old font back
	DeleteObject(font);                          // the stamps are made, font not needed
}

const float TEX_X[4] = {0, 1, 1, 0};
const float TEX_Y[4] = {1, 1, 0, 0};

void drawCell(int row, int col, int turns = 0)
{
	float left = -1 + (col + BOARD_OFFSET_COL) * CELL_SIZE;
	float bottom = -1 + (row + BOARD_OFFSET_ROW) * CELL_SIZE;
	float right = left + CELL_SIZE;
	float top = bottom + CELL_SIZE;

	glBegin(GL_QUADS);
	glTexCoord2f(TEX_X[(0 + turns) % 4], TEX_Y[(0 + turns) % 4]);
	glVertex2f(left, top);
	glTexCoord2f(TEX_X[(1 + turns) % 4], TEX_Y[(1 + turns) % 4]);
	glVertex2f(right, top);
	glTexCoord2f(TEX_X[(2 + turns) % 4], TEX_Y[(2 + turns) % 4]);
	glVertex2f(right, bottom);
	glTexCoord2f(TEX_X[(3 + turns) % 4], TEX_Y[(3 + turns) % 4]);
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
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textFood);
	glColor3f(1.0f, 1.0f, 1.0f);
	for (int i = 0; i < FOOD_QTY; i++) {
		drawCell(foodRow[i], foodCol[i]);
	}
	glDisable(GL_TEXTURE_2D);
}

int getTurns(int rowStep, int colStep) 
{
	if (rowStep == 1) return 1;
	if (colStep == -1) return 2;
	if (rowStep == -1) return 3;
	return 0;
}

void drawSnake()
{
	

	if (isGameOver) {
		glColor3f(0.5f, 0.5f, 0.5f);
	}
	else {
		glColor3f(1.0f, 1.0f, 1.0f);
	}

	glEnable(GL_TEXTURE_2D);
	for (int i = 0; i < snakeLength; i++) {
		int turns = 0;
		if (i == 0) {
			turns = getTurns(movedRow, movedCol);
			glBindTexture(GL_TEXTURE_2D, textSnakeHead);
		}
		else if (i == snakeLength - 1) {
			int rowStep = snakeRow[i - 1] - snakeRow[i];
			int colStep = snakeCol[i - 1] - snakeCol[i];
			turns = getTurns(rowStep, colStep);
			glBindTexture(GL_TEXTURE_2D, textSnakeTail);
		}
		else {
			glBindTexture(GL_TEXTURE_2D, textSnakeBody);
		}
		drawCell(snakeRow[i], snakeCol[i], turns);
	}
	glDisable(GL_TEXTURE_2D);
}

void drawText(float x, float y, const char* text) 
{
	glColor3f(0.0f, 0.0f, 0.0f);      // black ink
	glRasterPos2f(x, y);              // where the first letter starts
	glListBase(fontList);             // which set of stamps to use
	glCallLists((GLsizei)strlen(text), GL_UNSIGNED_BYTE, text);   // stamp each letter
}

void drawScore() {
	char text[32];
	sprintf_s(text, "Score: %d", score);
	drawText(-0.91f, 0.88f, text);
}

void display()
{
	glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	drawBoard();
	drawSnake();
	drawFood();
	drawScore();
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
	initTexture();
	initFont(hdc);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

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

	mciSendString("open music.wav type mpegvideo alias music", NULL, 0, NULL);
	resetGame();
	mciSendString("play music from 0 repeat", NULL, 0, NULL);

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

			int nextRow = snakeRow[0] + dirRow;
			int nextCol = snakeCol[0] + dirCol;

			movedRow = dirRow;
			movedCol = dirCol;

			if (isCrashed(nextRow, nextCol)) {
				isGameOver = true;
				SetWindowText(hWnd, "Game Over - Press R");
				PlaySound("gameover.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
			}
			else {
				int eatenIndex = findFood(nextRow, nextCol);
				if (eatenIndex != -1) 
				{
					score++;
					snakeLength++;
					PlaySound("eat.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
				}

				// Move Body
				for (int i = snakeLength - 1; i > 0; i--) {
					snakeRow[i] = snakeRow[i - 1];
					snakeCol[i] = snakeCol[i - 1];
				}
				snakeRow[0] += dirRow;
				snakeCol[0] += dirCol;

				if (eatenIndex != -1) placeFood(eatenIndex);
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