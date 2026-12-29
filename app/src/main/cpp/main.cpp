#include "raymob.h"
#define PASSOS_P 5
int main(void) {
  InitWindow(0, 0, "CFarm | Economie");
  SetTargetFPS(60);

  // tela
  const int w = GetScreenWidth(); //largura
  const int h = GetScreenHeight(); //largura

  // jogador + camera
  Vector2 player_position = {w/2.0f, h/2.0f};
  Vector2 cam = {w/2.0f, h/2.0f};
  bool acompanhar = true;

  
  // Inputs
  Texture2D __on_mov = LoadTexture("ui/moves/on.png");
  Texture2D __off_mov = LoadTexture("ui/moves/off.png");

  
  SetTextureFilter(__on_mov, TEXTURE_FILTER_POINT);
  SetTextureFilter(__off_mov, TEXTURE_FILTER_POINT);
  
  const int m  = (int)h/2;
  const int bm = (int)m/3;

  // retangulos
  Rectangle r_cima  = {bm, m, bm, bm};
  Rectangle r_baixo = {bm, m + bm*2, bm, bm};
  Rectangle r_esrq  = {0, m + bm, bm, bm};
  Rectangle r_dire  = {bm*2, m + bm, bm, bm};

  while (!WindowShouldClose()) {
    bool ints[4] = {false};
    if (GetTouchPointCount() > 0) {
      for (int i = 0; i < 4; i++)
        ints[i] = CheckCollisionPointRec(GetTouchPosition(0), botoes[i]);
    }
    if (ints[0]) player_position.y -= PASSOS_P;
    if (ints[1]) player_position.y += PASSOS_P;
    if (ints[2]) player_position.x -= PASSOS_P;
    if (ints[3]) player_position.x += PASSOS_P;

    Camera2D camera = {0};
    camera.target = acompanhar ? player_position : cam;
    camera.offset = (Vector2){ w/2.0f, h/2.0f };
    camera.zoom = 1.0f;

    BeginDrawing();
      ClearBackground(BLACK);
      // desenho mapa
      BeginMode2D(camera);
        DrawRectangleRec((Rectangle){0, 0, 32, 32},BLUE);
      EndMode2D();

      // desenho das ui
      for (int i = 0; i < 4; i++)
        DrawTexturePro(ints[i] ? on_mov : off_mov,
          (Rectangle){16*i, 0, 16, 16}, botoes[i],
          (Vector2){0, 0}, 0.0f, WHITE);
    EndDrawing();
  }
  CloseWindow();
  return 0;
}