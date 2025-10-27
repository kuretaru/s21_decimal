#include "../../s21_decimal.h"

/**
 * @brief Sets the sign of an s21_decimal.
 *
 * @param dst Pointer to the s21_decimal structure.
 * @param sign The desired sign: 0 for positive, 1 for negative.
 *             Any non-zero value for 'sign' will be treated as 1 (negative).
 */
void s21_set_sign(s21_decimal *dst, int sign) {
  if (dst != NULL) {
    if (sign != 0) {  // sign not 0, set a bit of a sign
      dst->bits[3] |= S21_SIGN_BIT_MASK;
    } else {  // sign is 0, return sign bit
      dst->bits[3] &= ~S21_SIGN_BIT_MASK;
    }
  }
}