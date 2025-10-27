#include <stddef.h>

#include "../../s21_decimal.h"

/**
 * @brief Multiplies the 96-bit mantissa of an s21_decimal by 10.
 * This is an internal helper function. The scale is NOT adjusted here.
 *
 * @param val Pointer to the s21_decimal whose mantissa is to be multiplied.
 * @return 0 on success.
 * @return 1 if overflow occurred (result > 2^96 - 1).
 */
int s21_helper_multiply_mantissa_by_10(s21_decimal *val) {
  int return_code = 1;  // Assume overflow

  if (val != NULL) {
    unsigned long long p0 = (unsigned int)val->bits[0];
    unsigned long long p1 = (unsigned int)val->bits[1];
    unsigned long long p2 = (unsigned int)val->bits[2];
    unsigned long long carry = 0;

    p0 *= 10ULL;
    carry = p0 >> 32;  // Transfer bits[0] to bits[1]
    val->bits[0] = (int)(p0 & 0xFFFFFFFFU);

    p1 = p1 * 10ULL + carry;
    carry = p1 >> 32;  // Transfer bits[1] to bits[2]
    val->bits[1] = (int)(p1 & 0xFFFFFFFFU);

    p2 = p2 * 10ULL + carry;
    if ((p2 >> 32) == 0) {  // Overflow check (bits[2])
      val->bits[2] = (int)(p2 & 0xFFFFFFFFU);
      return_code = 0;  // OK
    } else {
      return_code = 1;  // Overflow Error
    }
  }
  return return_code;
}