/*

  == notas ==
  a textura dos sprites devem swe 16 de largura e
  32 de altura como padrao (16x32)
*/

#include "raylib.h"
#pragma once
class PlayerSprites {
private:
  float norm;
  Texture2D dirs[8];

public:
  PlayerSprites(int h);
  void desenhar(short dir, Vector2 pos, bool movi);
  void descarregar();
};