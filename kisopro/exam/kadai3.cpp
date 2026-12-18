#include<stdio.h>
#include<math.h>

int main()
{
  double a, b, h;
  printf("バウムクーヘンの内径を入力");
  scanf("%lf", &a);
  b = 3 * a;
  h = 1.5 * a;
  printf("バウムクーヘンの大きさは以下の通りです\n");
  printf("内径: %f\n", a);
  printf("外径: %f\n", b);
  printf("高さ: %f\n", h);
  return 0;

}