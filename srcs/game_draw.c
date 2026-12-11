#include <chess.h>

#define BOXS 64

void draw_board(mlx_context *mlx, mlx_window *win)
{
	int counter = 0;
	int row = 0;
	t_vect2 max_cr = {0};
	t_vect2 start = {0};
	t_size box_size = {.width = 75, .height = 75};
	for (; start.y + box_size.height < HEIGHT && map[max_cr.y]; start.y += box_size.height, max_cr.y++)
	{
		counter = 0;
		max_cr.x = 0;
		for (start.x = 0; start.x + box_size.width < WIDTH && map[max_cr.y][max_cr.x]; start.x += box_size.width, max_cr.x++)
		{
			if (!counter)
			{
				counter = 1;
				draw_rect(mlx, win, start, box_size,
						(mlx_color){.rgba = (row ? WHITES : BLACKS)});
				draw_empty_rect(mlx, win, start, box_size,
						(mlx_color){.rgba = (row ? WHITE : BLACK)}, NULL, start);
			}
			else
			{
				counter = 0;
				draw_rect(mlx, win, start, box_size,
						(mlx_color){.rgba = (!row ? WHITES : BLACKS)});
				draw_empty_rect(mlx, win, start, box_size,
						(mlx_color){.rgba = (!row ? WHITE : BLACK)}, NULL, start);
			}
		}
		row = !row;
	}
}

void draw_pieces(mlx_context *mlx, mlx_window *win, t_vars *vars)
{
	//mlx_put_image_to_window(*mlx, *win, vars->pieces[0][0].image, 0, 0);
	uint8_t b_or_w = 0;
	t_vect2 start;
	t_vect2 max_cr = {0};
	t_size box_size = {.width = 75, .height = 75};
	for (start.y = 0; start.y + box_size.height < HEIGHT && map[max_cr.y]; start.y += box_size.height, max_cr.y++)
	{
		max_cr.x = 0;
		if (max_cr.y == 6)
			b_or_w = 1;
		for (start.x = 0; start.x + box_size.width < WIDTH && map[max_cr.y][max_cr.x]; start.x += box_size.width, max_cr.x++)
		{
			if (map[max_cr.y][max_cr.x] - '0' == BISHOP)
			{
				mlx_put_transformed_image_to_window(*mlx, *win,
					vars->pieces[map_color[max_cr.y][max_cr.x]]
					[BISHOP].image, start.x, start.y,
					75.0f / vars->pieces[map_color[max_cr.y][max_cr.x]]
					[BISHOP].width, 75.0f / vars->pieces[map_color[max_cr.y]
					[max_cr.x]][BISHOP].width, 0);
			}
			else if (map[max_cr.y][max_cr.x] - '0' == KING)
			{
				mlx_put_transformed_image_to_window(*mlx, *win,
					vars->pieces[map_color[max_cr.y][max_cr.x]]
					[KING].image, start.x, start.y,
					75.0f / vars->pieces[map_color[max_cr.y][max_cr.x]]
					[KING].width, 75.0f / vars->pieces[map_color[max_cr.y]
					[max_cr.x]][KING].width, 0);
			}
			else if (map[max_cr.y][max_cr.x] - '0' == KNIGHT)
			{
				mlx_put_transformed_image_to_window(*mlx, *win,
					vars->pieces[map_color[max_cr.y][max_cr.x]]
					[KNIGHT].image, start.x, start.y,
					75.0f / vars->pieces[map_color[max_cr.y][max_cr.x]]
					[KNIGHT].width, 75.0f / vars->pieces[map_color[max_cr.y]
					[max_cr.x]][KNIGHT].width, 0);
			}
			else if (map[max_cr.y][max_cr.x] - '0' == PAWN)
			{
				mlx_put_transformed_image_to_window(*mlx, *win,
					vars->pieces[map_color[max_cr.y][max_cr.x]]
					[PAWN].image, start.x, start.y,
					75.0f / vars->pieces[map_color[max_cr.y][max_cr.x]]
					[PAWN].width, 75.0f / vars->pieces[map_color[max_cr.y]
					[max_cr.x]][PAWN].width, 0);
			}
			else if (map[max_cr.y][max_cr.x] - '0' == QUEEN)
			{
				mlx_put_transformed_image_to_window(*mlx, *win,
					vars->pieces[map_color[max_cr.y][max_cr.x]]
					[QUEEN].image, start.x, start.y,
					75.0f / vars->pieces[map_color[max_cr.y][max_cr.x]]
					[QUEEN].width, 75.0f / vars->pieces[map_color[max_cr.y]
					[max_cr.x]][QUEEN].width, 0);
			}
			else if (map[max_cr.y][max_cr.x] - '0' == ROOK)
			{
				mlx_put_transformed_image_to_window(*mlx, *win,
					vars->pieces[map_color[max_cr.y][max_cr.x]]
					[ROOK].image, start.x, start.y,
					75.0f / vars->pieces[map_color[max_cr.y][max_cr.x]]
					[ROOK].width, 75.0f / vars->pieces[map_color[max_cr.y]
					[max_cr.x]][ROOK].width, 0);
			}
		}
	}
}
