#include "raylib.h"
#include <cmath>
#include "mov.h"
#define PASSOS_P 20

MoveClass::MoveClass(const int h) {
  //inputs
  tex = LoadTexture("ui/moves/setas.png");
  SetTextureFilter(tex, TEXTURE_FILTER_POINT);

  const float m  = h/2.0f;      // meio
  const float pc = h/12.0f;     // grade de 2
  const float bm = m/3.0f - pc; // separar botoes
  // retangulos
  botoes[0] = {pc + bm,      m - pc,           bm, bm}; // cima
  botoes[1] = {pc + bm,      m + bm*2.0f - pc, bm, bm}; // baixo
  botoes[2] = {pc + bm*2.0f, m + bm - pc,     bm, bm}; // direita
  botoes[3] = {pc + 0.0f,    m + bm - pc,      bm, bm}; // esquerda

  botoes[4] = {pc,        m,        bm, bm}; // noroeste
  botoes[5] = {pc + bm*2, m,        bm, bm}; // nordeste
  botoes[6] = {pc,        m + bm*2, bm, bm}; // sudoeste
  botoes[7] = {pc + bm*2, m + bm*2, bm, bm}; // sudeste
  
}
void MoveClass::desenhar() {
  if (!visivel) return;
  for (int i = 0; i < 8; i++)
    DrawTexturePro(
      tex,
      (Rectangle){16.0f*i, (unsigned char)(ints[i] ? 16.0f : 0.0f), 16.0f, 16.0f},
      botoes[i],
      (Vector2){0, 0}, 0.0f,
      (Color){255, 255, 255, (unsigned char)(ints[i] ? 120 : 255)}
  );
}
Vector2 MoveClass::evento(Vector2 p) {
  if (GetTouchPointCount() > 0) {
    for (int i = 0; i < 8; i++) {
      ints[i] = visivel && CheckCollisionPointRec(GetTouchPosition(0), botoes[i]);
      if (ints[i]) direcao = i;
    }
  }
  const float c = cos(45) * PASSOS_P;
  const float s = sin(45) * PASSOS_P;
  
  if (ints[0]) p.y -= PASSOS_P;
  if (ints[1]) p.y += PASSOS_P;
  if (ints[2]) p.x -= PASSOS_P;
  if (ints[3]) p.x += PASSOS_P;

  if (ints[4]) {
    p.x -= c;
    p.y -= s;
  };
  if (ints[5]) {
    p.x += c;
    p.y -= s;
  };
  if (ints[6]) {
    p.x -= c;
    p.y += s;
  };
  if (ints[7]) {
    p.x += c;
    p.y += s;
  };
  return p;
}
void MoveClass::descarregar() {
  UnloadTexture(on_mov);
  UnloadTexture(off_mov);
}