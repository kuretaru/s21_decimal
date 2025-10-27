#include "../../s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  int error = 0;
  if (result == NULL || !check_correct_value(&value))
    error = 1;
  else {
    int mod = my_truncate(&value);
    if ((value.bits[3] >> 31) & 1 && mod) {
      error = increment_decimal(&value);
    }
  }
  if (error == 0) *result = value;
  return error;
}