#include <stdio.h>
#include <math.h>

int main()
{
  double r;
  int n;
  printf("ホールケーキの半径は?");
  scanf("%lf", &r);
  printf("分配する人数は?");
  scanf("%d", &n);
  double h = r * 2 / 3;
  printf("半径:%f\n", r);
  printf("高さ:%f\n", h);
  printf("人数:%d\n", n);

  return 0;
}