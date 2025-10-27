#include "../../s21_decimal.h"

/**
 * @brief Initializes an s21_decimal structure to zero.
 * All bits, including sign and scale, are set to 0.
 *
 * @param dst Pointer to the s21_decimal structure to be zeroed.
 */
void s21_null_decimal(s21_decimal *dst) {
  if (dst != NULL) {
    dst->bits[0] = 0;
    dst->bits[1] = 0;
    dst->bits[2] = 0;
    dst->bits[3] = 0;
  }
}