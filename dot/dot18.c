// ==================================================
// 【種類】自主制作
//
// 【やること】
//   【自主制作のベース】バッファにためてから、まとめて画面に出す（ちらつきが減る）
//   ここから自由に改造してOK（生成AI使用OK）：色を変える／自分のキャラを描く／3枚以上にする など
//
// 【手順】
//   1. gcc dot18.c -o dot18 を実行し、./dot18 を実行して Enter を何回か押す
//   2. 配列や #define を書き換えて、自分の作品にする
//
// 【確認できたらOK】
//   ・自分で変えたところが表示に反映された
// ==================================================

#include <stdio.h>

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
    {_,K,H,S,K,S,H,S,K,S,H,H,K,_,_,_},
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
  static char buf[1 << 15];
  setvbuf(stdout, buf, _IOFBF, sizeof(buf));

  for (int k = 0; k < 10; k++) {
    printf("\033[H\033[J\033[?7l");

    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {
        int z = k % 2;
        int a = dot[z][y][x];

        printf("\033[48;5;%dm  \033[0m", a);
      }
      printf("\n");
    }

    fflush(stdout);
    getchar();
  }

  printf("\033[0m\033[?7h");
  fflush(stdout);

  return 0;
}
