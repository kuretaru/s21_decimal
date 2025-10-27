#include "../../s21_decimal.h"

/**
 * @brief Gets the sign of an s21_decimal.
 *
 * @param value The s21_decimal value.
 * @return 0 if positive or zero.
 * @return 1 if negative.
 */
int s21_get_sign(s21_decimal value) {
  return !!(value.bits[3] & S21_SIGN_BIT_MASK);
}