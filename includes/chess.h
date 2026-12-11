#ifndef CHESS_H
#define CHESS_H

#include <mlx.h>
#include <mlx_keycodes.h>
#include <mlx_extended.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

//UI
#define UNSELECTED 0
#define SELECTED 1
#define MENU 0
#define PLAY 1

//UX
#define CURSOR_SOUND 0

//GAME_TILES
#define WHITES 0xF5F0E6FF
#define BLACKS 0x343434FF

//COLORS
#define WHITE 0xE8E8E8FF
#define BLACK 0x555B66FF

//WINDOW SIZE
#define WIDTH 720
#define HEIGHT 640

//PIECES COLOR
#define WHITE_P 0
#define BLACK_P 1

//PIECES NAMES
#define BISHOP	0
#define KING	1
#define KNIGHT	2
#define PAWN	3
#define QUEEN	4
#define ROOK	5

extern char sound_path[1][128];

static int map_color[8][8] = {
	{0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0},
	{2, 2, 2, 2, 2, 2, 2, 2},
	{2, 2, 2, 2, 2, 2, 2, 2},
	{2, 2, 2, 2, 2, 2, 2, 2},
	{2, 2, 2, 2, 2, 2, 2, 2},
	{1, 1, 1, 1, 1, 1, 1, 1},
	{1, 1, 1, 1, 1, 1, 1, 1}
};

static char map[9][9] = {
	{"52041025"},
	{"33333333"},
	{"66666666"},
	{"66666666"},
	{"66666666"},
	{"66666666"},
	{"33333333"},
	{"52041025"}
};

typedef struct s_menu_selector
{
	uint8_t selected_box;
	mlx_color selected[2];
} t_menu_selector;

typedef struct s_vect2
{
	int x;
	int y;
} t_vect2;

typedef struct s_size
{
	int width;
	int height;
} t_size;

typedef struct s_images
{
	int width;
	int height;
	mlx_image image;
} t_images;

typedef struct s_vars
{
	uint8_t game_state;
	t_menu_selector menu;
	mlx_channel s_channel;
	mlx_sound sounds[2];
	mlx_context mlx;
	mlx_window win;
	mlx_image canvas;
	mlx_window canvas_win;
	t_images pieces[2][6];
} t_vars;

void update(void *arg);
void key_events(int key, void *param);
void window_events(int event, void *param);
void draw_start(mlx_context *mlx, mlx_window *win);
void draw_board(mlx_context *mlx, mlx_window *win);
void draw_pieces(mlx_context *mlx, mlx_window *win, t_vars *vars);
void draw_menu_widgets(mlx_context *mlx, mlx_window *win, t_vars *vars);
void draw_empty_rect(mlx_context *mlx, mlx_window *win, t_vect2 start,
		t_size size, mlx_color color, char *text, t_vect2 text_offset);
void draw_rect(mlx_context *mlx, mlx_window *win,
		t_vect2 start, t_size size, mlx_color color);

#endif
