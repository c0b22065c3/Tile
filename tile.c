#include <stdio.h>
#include <GL/glut.h>

#include "tile.h"

// ウィンドウサイズ
#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480

int tile_state[TILE_WIDTH][TILE_HEIGHT] = {0};

int now_x = 0;
int now_y = 0;

void tile(float begin_x, float begin_y, float size_x, float size_y, int colour)
{
	// 描画タイプの指定
	// 線を引くための筆を持つ

	// 線の色を指定
	switch (colour)
	{
		case 1: // 赤
			glBegin(GL_TRIANGLE_STRIP);
			glColor3d(0.8, 0.2, 0.2);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x, begin_y - size_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			break;

		case 2: // 橙
			glBegin(GL_TRIANGLE_STRIP);
			glColor3d(0.8, 0.4, 0.2);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x, begin_y - size_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			break;

		case 3: // 黄
			glBegin(GL_TRIANGLE_STRIP);
			glColor3d(0.8, 0.8, 0.2);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x, begin_y - size_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			break;

		case 4: // 緑
			glBegin(GL_TRIANGLE_STRIP);
			glColor3d(0.2, 0.8, 0.2);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x, begin_y - size_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			break;

		case 5: // 水
			glBegin(GL_TRIANGLE_STRIP);
			glColor3d(0.2, 0.8, 0.8);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x, begin_y - size_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			break;

		case 6: // 青
			glBegin(GL_TRIANGLE_STRIP);
			glColor3d(0.2, 0.2, 0.8);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x, begin_y - size_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			break;

		case 7: // 紫
			glBegin(GL_TRIANGLE_STRIP);
			glColor3d(0.8, 0.2, 0.8);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x, begin_y - size_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			break;

		case 8: // 白
			glBegin(GL_TRIANGLE_STRIP);
			glColor3d(0.8, 0.8, 0.8);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x, begin_y - size_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			break;

		case 9: // 黒
			glBegin(GL_TRIANGLE_STRIP);
			glColor3d(0.2, 0.2, 0.2);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x, begin_y - size_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			break;

		case -1: // カーソル
			glBegin(GL_LINE_LOOP);
			glColor3d(1.0, 0.0, 0.0);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			glVertex2d(begin_x, begin_y - size_y);
			break;

		default: // マス目
			glBegin(GL_LINE_LOOP);
			glColor3d(1.0, 1.0, 1.0);
			glVertex2d(begin_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y);
			glVertex2d(begin_x + size_x, begin_y - size_y);
			glVertex2d(begin_x, begin_y - size_y);
			break;
	}

	// 座標の指定

	// 筆を置く
	glEnd();
}

void display(void)
{
	glClear(GL_COLOR_BUFFER_BIT);

	float tile_size_x = 2.0 / (float)TILE_WIDTH;
	float tile_size_y = 2.0 / (float)TILE_HEIGHT;

	// タイルの描画
	for (int x = 0; x < TILE_WIDTH; x++)
	{
		for (int y = 0; y < TILE_HEIGHT; y++)
		{
			tile(-1.0 + tile_size_x * x, 1.0 - tile_size_y * y, tile_size_x, tile_size_y, tile_state[x][y]);
		}
	}

	tile(-1.0 + tile_size_x * now_x, 1.0 - tile_size_y * now_y, tile_size_x, tile_size_y, -1);

	// printf("%d %d %d\n", now_x, now_y, tile_state[now_x][now_y]);

	glFlush();
}

void keyboard(unsigned char _key, int _x, int _y)
{
	switch(_key)
	{
		case 'q':
			break;

		case 'w':
			if (now_y > 0) now_y--;
			break;

		case 'a':
			if (now_x > 0) now_x--;
			break;

		case 's':
			if (now_y < TILE_HEIGHT - 1) now_y++;
			break;

		case 'd':
			if (now_x < TILE_WIDTH - 1) now_x++;
			break;

		case 'r':
			for (int x = 0; x < TILE_WIDTH; x++)
			{
				for (int y = 0; y < TILE_HEIGHT; y++)
				{
					tile_state[x][y] = 0;
				}
			}
			break;
		
		case 32:
			tile_state[now_x][now_y] = 0;
			break;

		case '1':
			tile_state[now_x][now_y] = 1;
			break;

		case '2':
			tile_state[now_x][now_y] = 2;
			break;

		case '3':
			tile_state[now_x][now_y] = 3;
			break;

		case '4':
			tile_state[now_x][now_y] = 4;
			break;

		case '5':
			tile_state[now_x][now_y] = 5;
			break;

		case '6':
			tile_state[now_x][now_y] = 6;
			break;
			
		case '7':
			tile_state[now_x][now_y] = 7;
			break;

		case '8':
			tile_state[now_x][now_y] = 8;
			break;
			
		case '9':
			tile_state[now_x][now_y] = 9;
			break;

		default:
			break;
	}

	glutPostRedisplay();
}

void mouse(int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
	{
		// 左クリック
	}
}

// 描画を初期化
void init(void)
{
	glClearColor(0.0, 0.0, 0.0, 1.0);
}

int main(int argc, char *argv[])
{
	glutInit(&argc, argv); // OpenGLの初期化

	glutInitWindowPosition(100, 100); // ウィンドウの初期位置
	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT); // ウィンドウサイズ
	glutInitDisplayMode(GLUT_RGBA); // ディスプレイの表示モードの指定

	glutCreateWindow("タイル敷き詰め問題"); // string literal or argv(string)
	glutDisplayFunc(display); // ウィンドウ内に描画する関数

	glutKeyboardFunc(keyboard); // キーボード
	glutMouseFunc(mouse); // マウス
	init(); // 描画等の初期化

	// ループ
	glutMainLoop();

	return 0;
}
