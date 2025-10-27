#include "../../s21_decimal.h"

int s21_round(s21_decimal value, s21_decimal *result) {
  int error = 0;
  if (result == NULL || !check_correct_value(&value))
    error = 1;
  else {
    int sign = value.bits[3] & 0x80000000;
    int mod = my_truncate(&value);
    if (mod >= 5) {
      error = increment_decimal(&value);
    }
    value.bits[3] = (value.bits[3] & ~(0x80000000)) | sign;
  }
  if (error == 0) *result = value;
  return error;
}
