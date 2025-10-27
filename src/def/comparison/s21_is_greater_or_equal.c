#include "../../s21_decimal.h"

int s21_is_greater_or_equal(s21_decimal a, s21_decimal b) {
  int result = 0;
  if (check_correct_value(&a) && check_correct_value(&b)) {
    compare_result_t cmp = s21_compare(a, b);
    result = cmp == COMPARE_GREATER || cmp == COMPARE_EQUAL;
  }
  return result;
}
