#include<stdio.h>
#include<math.h>

int main()
{
  double a, b, h;
  printf("バウムクーヘンの内径を入力");
  scanf("%lf", &a);
  b = 3 * a;
  h = 1.5 * a;
  double pi = 3.14159;
  double v = (b * b - a * a) * h * pi / 4;
  printf("バウムクーヘンの体積は %f です\n", v);
  return 0;

}