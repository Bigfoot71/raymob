/*
  Esse cabeçalho e respobsavel na ui mobile de movimento

  ==== Classes ====
    MoveClass → responsavel pela entrada de movimento
    
    privado
      on_mov/off_mov → Texturq das setas
      botoes         → posicoes na tela
      ints           → Lista de botoes ativados

    publico
      evento         → aciona o processo de captar event9 de interacao
      desenhar       → desenhar na tela
      descarregar    → descarregar as textura da memoria

      visivel        → estado boleano dw visibilidade
      direcao        → direcao do player (id)
*/
#include "raylib.h"
#pragma once

class MoveClass {
private:
  Texture2D tex;
  Rectangle botoes[8];
  bool ints[8] = {false};

public:
  MoveClass(const int h);
  Vector2 evento(Vector2 p);
  void desenhar();
  void descarregar();
  bool visivel = true;
  int  direcao = 0;
};