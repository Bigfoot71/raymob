#include "raylib.h"
#include "player.h"

PlayerSprites::PlayerSprites(int h) {
  for (int i = 0; i < 8; i++) {
    dirs[i] = LoadTexture(TextFormat("textures/Sprites-Default/s%d.png", i));
    SetTextureFilter(dirs[i], TEXTURE_FILTER_POINT);
  }
  norm = (float)(h/12);
}
void PlayerSprites::desenhar(short dir, Vector2 pos, bool movi) {
  Rectangle src = {16.0f*(movi ? (short)(GetTime()*8) % 4 : 0), 0.0f, 16.0f, 32.0f};
  DrawTexturePro(
      dirs[dir],
      src,
      (Rectangle){pos.x, pos.y, norm, norm*2.0f},
      (Vector2){norm/2.0f, norm}, 0.0f,
      WHITE
  );
}
void PlayerSprites::descarregar() {
  for (int i = 0; i < 4; i++) UnloadTexture(dirs[i]);
}