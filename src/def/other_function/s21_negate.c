#include "../../s21_decimal.h"

int s21_negate(s21_decimal value, s21_decimal *result) {
  int error = 0;
  if (result == NULL || !check_correct_value(&value))
    error = 1;
  else {
    uint32_t mask = (uint32_t)1 << 31;
    value.bits[3] ^= mask;
    *result = value;
  }
  return error;
}