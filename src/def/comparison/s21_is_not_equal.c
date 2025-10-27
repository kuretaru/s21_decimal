#include "../../s21_decimal.h"

int s21_is_not_equal(s21_decimal a, s21_decimal b) {
  int result = 0;
  if (check_correct_value(&a) && check_correct_value(&b)) {
    result = !s21_is_equal(a, b);
  }
  return result;
}
