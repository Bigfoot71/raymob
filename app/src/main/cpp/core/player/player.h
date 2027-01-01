/*
  ==== Classes ====
    PlayerSprites → Classe responsavel por desenbar
                     os sprites do player na tela
    PlayerG       → classe responsavel pelos controles
                     do player
    CameraPr      → classw da camera
  == notas ==
    a textura dos sprites devem swe 16 de largura e
    32 de altura como padrao (16x32)
*/

#include "raylib.h"
#include "../../gui/mov-gui/mov.h"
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

class PlayerG {
private:
  Vector2 ps = {0.5f, 0.5f};
  int h;
  
public:
  PlayerG(int height);
  Vector2 getDir(MoveClass mov);
  Vector2 player_position;
  bool movi = true;
  short dir;
};

class CameraPr {
private:
  bool acompanhar = true;
  int w, h;
public:
  CameraPr(int w, int h);
  void atualizar(const Vector2 player_position);
  Vector2 cam;
  Camera2D camera = {0};
};