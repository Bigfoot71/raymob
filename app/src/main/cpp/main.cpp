#include "raymob.h"

#include "gui/mov-gui/mov.h"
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
  PlayerG pg(h);
  CameraPr cp(w, h);
  
  while (!WindowShouldClose()) {
    Vector2 pp = pg.getDir(mov);
    cp.atualizar(w, h, pp);
    BeginDrawing();
      ClearBackground(BLACK);
      // desenho mapa
      BeginMode2D(cp.camera);
        ps.desenhar(pg.dir, pp, pg.dir + 1 != 0); // player sprite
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