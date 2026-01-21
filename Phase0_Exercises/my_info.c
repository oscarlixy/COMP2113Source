#include <stdio.h>

int main() {
  char name[] = "Oscar";
  int age = 19;
  float height = 1.75;
  float weight = 72.5;
  printf("Name:%s\n", name);
  printf("Age:%d\n", age);
  printf("Height:%.2fmi\n", height);
  printf("Weight:%.fkg\n", weight);
  printf("BMI:%.2f\n", weight / (height * height));
  return 0;
}