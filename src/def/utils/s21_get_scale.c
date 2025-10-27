#include "../../s21_decimal.h"

/**
 * @brief Gets the scale (exponent) of an s21_decimal.
 * The scale indicates the power of 10 to divide the integer part.
 *
 * @param value The s21_decimal value.
 * @return The scale value (0-28).
 *         If bits[3] contains an invalid scale, the behavior might depend
 *         on how strictly it's masked; here we assume it's masked to 8 bits.
 */
int s21_get_scale(s21_decimal value) {
  return (value.bits[3] & S21_SCALE_MASK) >> S21_SCALE_SHIFT;
}