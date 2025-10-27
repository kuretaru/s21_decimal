#include "../../s21_decimal.h"

/**
 * @brief Sets the scale (exponent) of an s21_decimal.
 *
 * @param dst Pointer to the s21_decimal structure.
 * @param scale The desired scale value (0-28). Input is typically masked or
 * checked by the caller or assumed valid. This function directly sets the bits.
 *              Invalid scale values outside 0-28 might lead to undefined
 * behavior if not handled by the caller or a stricter API.
 */
void s21_set_scale(s21_decimal *dst, int scale) {
  if (dst != NULL) {
    int sign_part = dst->bits[3] & S21_SIGN_BIT_MASK;  // Save the sign
    dst->bits[3] = sign_part;  // Restore the sign, but null the rest
    // New scale in [0, 28]
    dst->bits[3] |= (scale << S21_SCALE_SHIFT) & S21_SCALE_MASK;
  }
}