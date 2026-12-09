
#include "mml_lib.h"

int main(void)
{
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

  mml_to_wav(mml1, "mml1.wav");
  mml_to_wav(mml2, "mml2.wav");

  // 2つの音源を同時に再生
  system("afplay mml1.wav & afplay mml2.wav; wait");

  return 0;
}
