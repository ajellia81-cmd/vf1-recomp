#pragma once
struct SDL_Renderer;
struct SDL_Texture;

// Draw native colour correction between the game composite and SDL overlays.
bool ios_draw_game_colours(SDL_Renderer *renderer, SDL_Texture *picture, const float (&uniforms)[12]);
bool ios_game_colours_failed();
void ios_reset_game_colours();
