// ==================================================
// 【課題】キャラとテーマ曲を作ろう（このファイルがベース）
//
// 【これは何？】
//   キャラのドット絵アニメと、テーマ曲（MML）を同時に流す見本。
//   今はすだちくんと、短いジングルが入っている。ここを自分の作品に書き換える
//
// 【動かし方】
//   cd kadai
//   gcc kadai.c -o kadai && ./kadai
//     → 曲が流れて、キャラが自動で動く（止めるときは control＋C）
//
// 【書き換えるところ】
//   ① テーマ曲：下の theme[] の MML（mml/README.md の早見表を見る）
//   ② 色：#define の数字（dot/dot12.c で256色の見本が見られる）
//   ③ キャラ：配列 dot の中身（2枚。増やすなら dot[3][16][16] にして FRAMES も変える）
//   ④ 動きの速さ：SPEED（1コマを表示する時間。マイクロ秒）
//
// 【自分で決めること】
//   ・何を紹介するキャラにする？（場所・人・もの・自分の好きなこと…なんでもOK）
//   ・そのキャラに合う曲は、どんな感じ？（速さ・音色・明るい／暗い）
// ==================================================

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../mml/mml_lib.h"

#define FRAMES 2        // 絵の枚数
#define LOOPS  80       // 表示するコマ数
#define SPEED  112500   // 1コマの表示時間

#define _ 210
#define K 237
#define R 160
#define W 255
#define H 181
#define S 223
#define E 37

// _ 背景
// K 輪郭・メイド服
// R サンタ帽
// W 白い装飾・エプロン
// H 髪の毛
// S 肌色
// E 瞳

unsigned char dot[2][16][16] = {
  {
    // 1枚目：通常
    {_,_,_,_,_,_,_,K,K,K,K,_,_,_,_,_},
    {_,_,_,_,_,_,K,R,R,R,R,K,_,_,_,_},
    {_,_,_,_,K,K,R,R,R,R,R,R,K,_,_,_},
    {_,_,_,K,W,W,W,W,R,R,R,R,K,_,_,_},
    {_,_,K,W,W,W,W,W,W,W,K,W,W,K,_,_},
    {_,_,K,H,H,H,H,H,H,H,W,K,K,_,_,_},
    {_,K,H,H,H,H,H,H,H,H,H,H,K,_,_,_},
    {_,K,H,H,S,H,H,H,S,H,H,H,K,_,_,_},
    {_,K,H,S,E,S,H,S,E,S,H,H,K,_,_,_},
    {_,K,H,H,S,S,S,S,S,S,H,H,K,_,_,_},
    {_,_,K,H,H,S,S,S,S,H,H,K,_,_,_,_},
    {_,_,K,H,K,W,H,W,K,H,K,_,_,_,_,_},
    {_,K,H,H,K,W,W,W,K,H,H,K,_,_,_,_},
    {_,K,H,K,W,W,W,W,W,K,H,K,_,_,_,_},
    {_,_,K,K,K,K,K,K,K,K,K,_,_,_,_,_},
    {_,_,_,_,K,W,K,K,W,K,_,_,_,_,_,_},
  },
  {
    // 2枚目：まばたき
    {_,_,_,_,_,_,_,K,K,K,K,_,_,_,_,_},
    {_,_,_,_,_,_,K,R,R,R,R,K,_,_,_,_},
    {_,_,_,_,K,K,R,R,R,R,R,R,K,_,_,_},
    {_,_,_,K,W,W,W,W,R,R,R,R,K,_,_,_},
    {_,_,K,W,W,W,W,W,W,W,K,W,W,K,_,_},
    {_,_,K,H,H,H,H,H,H,H,W,K,K,_,_,_},
    {_,K,H,H,H,H,H,H,H,H,H,H,K,_,_,_},
    {_,K,H,H,S,H,H,H,S,H,H,H,K,_,_,_},
    {_,K,H,K,K,S,H,S,K,K,H,H,K,_,_,_},
    {_,K,H,H,S,S,S,S,S,S,H,H,K,_,_,_},
    {_,_,K,H,H,S,S,S,S,H,H,K,_,_,_,_},
    {_,_,K,H,K,W,H,W,K,H,K,_,_,_,_,_},
    {_,K,H,H,K,W,W,W,K,H,H,K,_,_,_,_},
    {_,K,H,K,W,W,W,W,W,K,H,K,_,_,_,_},
    {_,_,K,K,K,K,K,K,K,K,K,_,_,_,_,_},
    {_,_,_,_,K,W,K,K,W,K,_,_,_,_,_,_},
  },
};

int main(void)
{
  // ==========================================
  // ① テーマ曲：Carol of the Bells
  // ==========================================

  // 主旋律
  char mml1[] =
    "T160 @0 Q8 L8 V15 o5 "
    "B-4 A8 B-8 G4 "
    "B-4 A8 B-8 G4 "
    "B-4 A8 B-8 G4 "
    "B-4 A8 B-8 G4 "
    "B-4 A8 B-8 G4 "
    "B-4 A8 B-8 G4 "
    "B-4 A8 B-8 G4 "
    "B-4 A8 B-8 G4 ";

  // 低音
  char mml2[] =
    "T160 @0 Q8 L8 V10 o4 "
    "G2. F2. E-2. D2. "
    "G2. F2. E-2. D2. ";

  // MMLをWAVファイルに変換
  mml_to_wav(mml1, "mml1.wav");
  mml_to_wav(mml2, "mml2.wav");

  // 2つの音源をバックグラウンドで同時再生
  system("afplay mml1.wav & afplay mml2.wav &");

  // ==========================================
  // ② キャラクターのアニメーション
  // ==========================================

  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));

  for (int k = 0; k < LOOPS; k++) {

    // 画面消去
    printf("\033[H\033[J\033[?7l");

    // 1回まばたきする
    int z = (k % 25 >= 22) ? 1 : 0;

    // ドット絵を表示
    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {

        int a = dot[z][y][x];

        printf("\033[48;5;%dm  \033[0m", a);
      }

      printf("\n");
    }

    // まとめて画面に出す
    fflush(stdout);

    // 次のコマまで待つ
    usleep(SPEED);
  }

  // 最後に目を開いた状態に戻す
  printf("\033[H\033[J");

  for (int y = 0; y < 16; y++) {
    for (int x = 0; x < 16; x++) {
      printf("\033[48;5;%dm  \033[0m", dot[0][y][x]);
    }
    printf("\n");
  }

  // ターミナルの設定を元に戻す
  printf("\033[0m\033[?7h");
  fflush(stdout);

  return 0;
}
