#include <stdio.h>
#include <math.h>

double soujouheikin(double a, double b)
{
  double modorichi;
  modorichi = sqrt(a * b);
  return modorichi;
}

int main()
{
  double a, b;
  printf("正の実数を入力してください");
  scanf("%lf", &a);
  printf("正の実数を入力してください");
  scanf("%lf", &b);
  printf("%f と %f の相乗平均は %f です\n", a, b, soujouheikin(a, b));
  return 0;
}