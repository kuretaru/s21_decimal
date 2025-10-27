#include "../../s21_decimal.h"

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int error = 0;
  if (result == NULL || !check_correct_value(&value))
    error = 1;
  else {
    my_truncate(&value);
    *result = value;
  }
  return error;
}