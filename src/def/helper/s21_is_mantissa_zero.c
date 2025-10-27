#include "../../s21_decimal.h"

/**
 * @brief Checks if the mantissa of an s21_decimal is zero.
 *
 * @param val The s21_decimal to check.
 * @return int 1 if the mantissa (bits[0], bits[1], bits[2]) is zero, 0
 * otherwise.
 */
int s21_is_mantissa_zero(s21_decimal val) {
  return (val.bits[0] == 0 && val.bits[1] == 0 && val.bits[2] == 0);
}