#include "raylib.h"
#include "player.h"
#include "../../gui/mov-gui/mov.h"

PlayerSprites::PlayerSprites(int h) {
  for (int i = 0; i < 8; i++) {
    dirs[i] = LoadTexture(TextFormat("textures/Sprites-Default/s%d.png", i));
    SetTextureFilter(dirs[i], TEXTURE_FILTER_POINT);
  }
  norm = (float)(h/12);
}
void PlayerSprites::desenhar(short dir, Vector2 pos, bool movi) {
  Rectangle src = {16.0f*(movi ? (short)(GetTime()*8) % 4 : 0), 0.0f, 32.0f, 64.0f};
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

PlayerG::PlayerG(int height) {
  const int nor = height / 12.0f;
  h = height;
  dir = 0;
  player_position = {ps.x * nor, ps.y * nor};
}
Vector2 PlayerG::getDir(MoveClass mov) {
  const int nor = h / 12.0f;
  Vector2 ant = player_position;
  player_position = movi ? mov.evento(player_position) : player_position;
  ps = (Vector2){player_position.x / nor, player_position.y / nor};
  const float dx = player_position.x - ant.x;
  const float dy = player_position.y - ant.y;
  dir = -1;
  if (dy > 0) dir = 0;
  if (dy < 0) dir = 1;
  if (dx > 0) dir = 2;
  if (dx < 0) dir = 3;
  if (dy > 0 && dx < 0) dir = 4;
  if (dy > 0 && dx > 0) dir = 5;
  if (dy < 0 && dx < 0) dir = 6;
  if (dy < 0 && dx > 0) dir = 7;
  return player_position;
}
CameraPr::CameraPr(int width, int height) {
  w = width;
  h = height;
  cam = {width/2.0f, height/2.0f};
}
void CameraPr::atualizar(const Vector2 player_position) {
  camera.target = acompanhar ? player_position : cam;
  camera.offset = (Vector2){w/2.0f, h/2.0f };
  camera.zoom = 1.0f;
}
/**************************************************

    __caneera culling (camera 2d)__

        (analise)

#include <algorithm>

struct BitMap {
  int x, y, material, color;;
};
typedef BitMap[][] bitmap_r;

bitmap_r mapaRenderizavel(const BitMap* mapa) {
  Rectangle camBounds = GetCameraWorldBounds(camera);

  bitmap_r saida;
  int startCol = std::max(0, (int)(camBounds.x / TILE_SIZE));
  int endCol   = std::min(MAP_COLS - 1, (int)((camBounds.x + camBounds.width) / TILE_SIZE));
  int startRow = std::max(0, (int)(camBounds.y / TILE_SIZE));
  int endRow   = std::min(MAP_ROWS - 1, (int)((camBounds.y + camBounds.height) / TILE_SIZE));

  int [i, j] = [0, 0];
  for (int y = startRow; y <= endRow; y++) {
    for (int x = startCol; x <= endCol; x++) {
      // Draw only tiles inside the visible grid slice
      saida[i][j] = map[y][x];
      j++;
    }
    i++;
  }
}
*/