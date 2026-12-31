#include "raymob.h"

#include "gui/move-gui/mov.h"
#include "core/player/player.h"
int main(void) {
  InitWindow(0, 0, "CFarm | Economie");
  SetTargetFPS(60);

  // tela
  const int w = GetScreenWidth(); //largura
  const int h = GetScreenHeight(); //largura

  // jogador + camera
  PlayerSprites ps(h);
  MoveClass mov(h); // movimento
  Vector2 player_position = {w/2.0f, h/2.0f};
  Vector2 cam = {w/2.0f, h/2.0f};
  bool acompanhar = true;
  bool mov = true;
  short dir = 0;
  
  while (!WindowShouldClose()) {
    // input
    Vector2 ant = player_position;
    player_position = mov? mov.evento(player_position) : player_position;
    float dx = player_position.x - antes.x;
    float dy = player_position.y - antes.y;
    if (dy > 0) dir = 0;
    if (dy < 0) dir = 1;
    if (dx > 0) dir = 2;
    if (dx < 0) dir = 3;
    
    Camera2D camera = {0};
    camera.target = acompanhar ? player_position : cam;
    camera.offset = (Vector2){ w/2.0f, h/2.0f };
    camera.zoom = 1.0f;

    BeginDrawing();
      ClearBackground(BLACK);
      // desenho mapa
      BeginMode2D(camera);
        ps.desenhar(dir, player_position, dy != 0 || dx != 0);
      EndMode2D();

      // === desenho das ui
      mov.desenhar();
    EndDrawing();
  }
  mov.descarregar();
  ps.descarregar();
  CloseWindow();
  return 0;
}