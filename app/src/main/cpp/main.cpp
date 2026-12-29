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
  Texture2D on_mov = LoadTexture("ui/moves/on.png");
  Texture2D off_mov = LoadTexture("ui/moves/off.png");

  
  SetTextureFilter(on_mov, TEXTURE_FILTER_POINT);
  SetTextureFilter(off_mov, TEXTURE_FILTER_POINT);
  
  const float m  = h/2.0f;
  const float bm = m/3.0f;

  // retangulos
  Rectangle botoes[4] = {
    {bm, m, bm, bm},          // cima
    {bm, m + bm*2.0f, bm, bm},   // baixo
    {0.0f, m + bm, bm, bm},      // esquerda
    {bm*2.0f, m + bm, bm, bm}    // direita
  };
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
        DrawRectangleRec((Rectangle){0.0f, 0.0f, 32.0f, 32.0f},BLUE);
      EndMode2D();

      // desenho das ui
      for (int i = 0; i < 4; i++)
        DrawTexturePro(ints[i] ? on_mov : off_mov,
          (Rectangle){16.0f*i, 0.0f, 16.0f, 16.0f}, botoes[i],
          (Vector2){0, 0}, 0.0f, WHITE);
    EndDrawing();
  }
  CloseWindow();
  return 0;
}