#include <chess.h>

char sound_path[1][128] = {"./res/sounds/cursor.wav"};

//NEDD TO UPDATE .h TOO

void load_images(t_vars *vars)
{
	vars->pieces[0][BISHOP].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/b-bishop.png",
			&vars->pieces[0][BISHOP].width, &vars->pieces[0][BISHOP].height);
	vars->pieces[0][KING].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/b-king.png",
			&vars->pieces[0][KING].width, &vars->pieces[0][KING].height);
	vars->pieces[0][KNIGHT].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/b-knight.png",
			&vars->pieces[0][KNIGHT].width, &vars->pieces[0][KNIGHT].height);
	vars->pieces[0][PAWN].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/b-pawn.png",
			&vars->pieces[0][PAWN].width, &vars->pieces[0][PAWN].height);
	vars->pieces[0][QUEEN].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/b-queen.png",
			&vars->pieces[0][QUEEN].width, &vars->pieces[0][QUEEN].height);
	vars->pieces[0][ROOK].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/b-rook.png",
			&vars->pieces[0][ROOK].width, &vars->pieces[0][ROOK].height);

	vars->pieces[1][BISHOP].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/w-bishop.png",
			&vars->pieces[1][BISHOP].width, &vars->pieces[1][BISHOP].height);
	vars->pieces[1][KING].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/w-king.png",
			&vars->pieces[1][KING].width, &vars->pieces[1][KING].height);
	vars->pieces[1][KNIGHT].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/w-knight.png",
			&vars->pieces[1][KNIGHT].width, &vars->pieces[1][KNIGHT].height);
	vars->pieces[1][PAWN].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/w-pawn.png",
			&vars->pieces[1][PAWN].width, &vars->pieces[1][PAWN].height);
	vars->pieces[1][QUEEN].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/w-queen.png",
			&vars->pieces[1][QUEEN].width, &vars->pieces[1][QUEEN].height);
	vars->pieces[1][ROOK].image = mlx_new_image_from_file(vars->mlx, "./res/pieces/w-rook.png",
			&vars->pieces[1][ROOK].width, &vars->pieces[1][ROOK].height);
}

int main(void)
{
	t_vars vars = { 0 };
	vars.menu.selected[UNSELECTED] = (mlx_color){.rgba = 0x000000FF};
	vars.menu.selected[SELECTED] = (mlx_color){.rgba = 0x00B300FF};
	vars.mlx = mlx_init();


	mlx_set_fps_goal(vars.mlx, 60);
	mlx_set_font(vars.mlx, "./Roboto-Regular.ttf");
	mlx_set_font_scale(vars.mlx, "./Roboto-Regular.ttf", 24.f);
    mlx_window_create_info info = { 0 };
    info.title = "Magic Chess";
    info.width = WIDTH;
    info.height = HEIGHT;
    vars.win = mlx_new_window(vars.mlx, &info);

	vars.canvas = mlx_new_image(vars.mlx, WIDTH, HEIGHT);
	vars.s_channel = mlx_new_audio_channel(vars.mlx);
	float sound_duration;
	vars.sounds[CURSOR_SOUND] = mlx_new_sound_from_wav(vars.mlx, sound_path[0], &sound_duration);

	//CREATE CANVAS WINDOWS, i cant put strings directly on the image, so this thing is helpfull
    mlx_window_create_info canvas_info = { 0 };
    canvas_info.render_target = vars.canvas;
    canvas_info.title = NULL;
    canvas_info.width = WIDTH;
    canvas_info.height = HEIGHT;

    vars.canvas_win = mlx_new_window(vars.mlx, &canvas_info);
	
	load_images(&vars);

	mlx_add_loop_hook(vars.mlx, update, &vars);

	mlx_on_event(vars.mlx, vars.win, MLX_WINDOW_EVENT, window_events, vars.mlx);
	mlx_on_event(vars.mlx, vars.win, MLX_KEYDOWN, key_events, &vars);

    mlx_loop(vars.mlx);

	mlx_destroy_sound(vars.mlx, vars.sounds[CURSOR_SOUND]);
	mlx_destroy_audio_channel(vars.mlx, vars.s_channel);
	mlx_destroy_image(vars.mlx, vars.canvas);
	for (size_t i = 0; i < 2; ++i)
	{
		for (size_t j = 0; j < 6; ++j)
			mlx_destroy_image(vars.mlx, vars.pieces[i][j].image);
	}
    mlx_destroy_window(vars.mlx, vars.canvas_win);
    mlx_destroy_window(vars.mlx, vars.win);
    mlx_destroy_context(vars.mlx);
}
