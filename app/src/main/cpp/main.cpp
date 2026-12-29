#include "raymob.h"
#define PASSOS_P 5;
int main(void) {
  InitWindow(0, 0, "CFarm | Economie");
  SetTargetFPS(60);

  // tela
  const int w = GetScreemWidth(); //largura
  const int h = GetScreenHeight(); //largura

  // jogador + camera
  Vector2D player_position = {w/2.0f, h/2.0f};
  Vector2D cam = {w/2.0f, h/2.0f};
  bool acompanhar = true;

  
  // Inputs
  Texture2D __on_mov = LoadTexture("ui/moves/on.png");
  Texture2D __off_mov = LoadTexture("ui/moves/off.png");

  
  SetTextureFilter(__on_mov, TEXTURE_FILTER_POINT);
  SetTextureFilter(__off_mov, TEXTURE_FILTER_POINT);
  
  const int m  = (int)h/2;
  const int bm = (int)m/3;
  bool ints[4] = {false, false, false, false};

  // retangulos
  Rectangle r_cima  = {bm, m, bm, bm};
  Rectangle r_baixo = {bm, m + bm*2, bm, bm};
  Rectangle r_esrq  = {0, m + bm, bm, bm};
  Rectangle r_dire  = {bm*2, m + bm, bm, bm};

  while (!WindowShouldClose()) {
    if (GetTouchPointCount() > 0) {
      if ((ints[0] = CheckCollisionPointRec(GetTouchPosition(0), r_cima))) player_position.y -= PASSOS_P;
      if ((ints[1] = CheckCollisionPointRec(GetTouchPosition(0), r_baixo))) player_position.y += PASSOS_P;
      if ((ints[2] = CheckCollisionPointRec(GetTouchPosition(0), r_esrq))) player_position.x -= PASSOS_P;
      if ((ints[3] = CheckCollisionPointRec(GetTouchPosition(0), r_dire))) player_position.x += PASSOS_P;
    }

    Camera2D camera = {0};
    camera.target = acompanhar ? player_position : cam;
    camera.offset = (Vector2){ w/2.0f, h/2.0f };
    camera.rotation = .0f;
    camera.zoom = 1.0f

    BeginDrawing();
      ClearBackground(RAYBLACK);
      // desenho mapa
      BeginMode2D(camera);
        DrawRectangle((Rectangle){0, 0, 32, 32}, RAYBLUE);
      EndMode2D();

      // desenho das ui
      DrawTexturePro(ints[0] ? __on_mov : __off_mov, (Rectangle){16 * 0, 0, 16, 16}, r_cima, (Vector2D){0, 0}, 0.0f, RAYWHITE);
      DrawTexturePro(ints[1] ? __on_mov : __off_mov, (Rectangle){16 * 1, 0, 16, 16}, r_baixo, (Vector2D){0, 0}, 0.0f, RAYWHITE);
      DrawTexturePro(ints[2] ? __on_mov : __off_mov, (Rectangle){16 * 2, 0, 16, 16}, r_esrq, (Vector2D){0, 0}, 0.0f, RAYWHITE);
      DrawTexturePro(ints[3] ? __on_mov : __off_mov, (Rectangle){16 * 3, 0, 16, 16}, r_dire, (Vector2D){0, 0}, 0.0f, RAYWHITE);

    EndDrawing();
  }
  CloseWindow();
  return 0;
}