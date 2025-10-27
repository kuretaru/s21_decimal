#include "../../s21_decimal.h"

int s21_trim_trailing_zeros(s21_decimal *value) {
  if (!value) return 1;

  s21_decimal temp = *value;
  int scale = s21_get_scale(temp);

  while (s21_get_scale(*value) > 0 && !s21_is_mantissa_zero(*value)) {
    s21_decimal temp = *value;

    if (!div_by_10(&temp)) {
      s21_set_scale(&temp, --scale);
      *value = temp;
    } else {
      break;
    }
  }

  return 0;
}