#include <stdio.h>
#include <math.h>

double baumkuchen(double a)
{
  double b, h;
  b = 3 * a;
  h = 1.5 * a;
  double pi = 3.14159;
  double v = (b * b - a * a) * h * pi / 4;
  return v;
}
int main()
{
  double a;
  printf("バウムクーヘンの内径を入力");
  scanf("%lf", &a);
  double v = baumkuchen(a);
  printf("バウムクーヘンの体積は %f です\n", v);
  if(0 < v && v <= 100)
  {
    printf("Sサイズ\n");
  }
  else if(100 < v && v <= 200)
  {
    printf("Mサイズ\n");
  }
  else if(200 < v && v <= 400)
  {
    printf("Lサイズ\n");
  }
  else if(v > 400)
  {
    printf("あまり欲張ってはいけない\n");
  }
  else 
  {
    printf("ありえない\n");
  }
  return 0;
}