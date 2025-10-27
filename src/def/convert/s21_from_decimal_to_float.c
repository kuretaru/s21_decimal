#include <math.h>  // pow, ldexp
#include <stddef.h>

#include "../../s21_decimal.h"  // s21_get_scale, s21_get_sign

/**
 * @brief Converts an s21_decimal to a float.
 * Precision loss may occur.
 *
 * @param src The source s21_decimal value.
 * @param dst Pointer to the destination float.
 * @return 0 on success (OK).
 * @return 1 on conversion error (e.g., dst is NULL).
 *         Note: Malformed src (e.g. invalid scale) might lead to
 *         undefined behavior or incorrect results rather than error 1,
 *         as per problem description focusing on dst NULL.
 */
int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int return_code = 1;  // Assume error

  if (dst != NULL) {
    double temp_val =
        0.0;  // Use double for intermediate calculations to maintain precision
    int scale =
        s21_get_scale(src);  // Assumes s21_get_scale handles bits[3] correctly

    // Construct the 96-bit unsigned mantissa value by summing its parts.
    // Each part (bits[0], bits[1], bits[2]) is treated as an unsigned 32-bit
    // integer. Casting to (unsigned int) before (double) is crucial.
    temp_val = (double)(unsigned int)src.bits[0];  // Lowest 32 bits
    temp_val += ldexp((double)(unsigned int)src.bits[1],
                      32);  // Middle 32 bits (value * 2^32)
    temp_val += ldexp((double)(unsigned int)src.bits[2],
                      64);  // Highest 32 bits (value * 2^64)

    // It's implied src is a valid s21_decimal. If scale could be invalid
    // (e.g. <0 or >28 due to malformed src), further checks might be needed.
    // The problem statement generally implies valid scales (0-28) for input
    // decimals.

    if (scale > 0 &&
        scale <= 28) {  // Apply the scale if it's positive and valid
      temp_val /= pow(10.0, scale);
    }
    // If scale is 0, no division is needed.
    // Invalid scales (e.g., > 28) are not explicitly handled here for division
    // as s21_get_scale should return a value in [0,28] for a valid decimal.
    // If an invalid scale somehow gets through, pow might behave unexpectedly
    // or the result would be incorrect.

    if (s21_get_sign(src)) {
      temp_val = -temp_val;
    }

    *dst = (float)temp_val;  // Casting double to float handles Inf/Subnormal
                             // and precision loss
    return_code = 0;         // OK
  }
  return return_code;
}