#include "../../s21_decimal.h"

/**
 * @brief Copies only the 96-bit mantissa from one decimal to another.
 * @param src Pointer to the source decimal.
 * @param dest Pointer to the destination decimal.
 */
// static void _s21_copy_mantissa(const s21_decimal *src, s21_decimal *dest) {
//   if (src && dest) {
//     dest->bits[0] = src->bits[0];
//     dest->bits[1] = src->bits[1];
//     dest->bits[2] = src->bits[2];
//   }
// }

/**
 * @brief Checks if the least significant bit of the mantissa is 1 (i.e., odd).
 * @param value Pointer to the decimal to check.
 * @return int 1 if the mantissa is odd, 0 otherwise. Returns 0 if value is
 * NULL.
 */
static int _s21_is_mantissa_lsb_odd(const s21_decimal *value) {
  if (value == NULL) {
    return 0;
  }
  return (value->bits[0] & 1);
}

/**
 * @brief Increments the 96-bit mantissa of a decimal by one.
 * @param value Pointer to the decimal to increment.
 * @return int 0 on success, 1 on overflow.
 */
static int _s21_increment_mantissa(s21_decimal *value) {
  if (value == NULL) {
    return 1;  // Overflow/Error
  }
  unsigned long long temp_sum;
  unsigned int carry = 1;

  for (int i = 0; i < 3 && carry > 0; i++) {
    temp_sum = (unsigned long long)(unsigned)value->bits[i] + carry;
    value->bits[i] = (int)temp_sum;
    carry = (unsigned int)(temp_sum >> 32);
  }

  return carry;  // 1 if overflow, 0 otherwise
}

/**
 * @brief Divides a 96-bit mantissa by 10, returning quotient and remainder.
 * @param src Pointer to the source decimal (dividend).
 * @param dest_quotient Pointer to store the resulting quotient.
 * @param remainder_val Pointer to store the remainder.
 * @return int 0 for OK.
 */
static int _s21_divide_mantissa_by_10_with_remainder(const s21_decimal *src,
                                                     s21_decimal *dest_quotient,
                                                     int *remainder_val) {
  if (src == NULL || dest_quotient == NULL || remainder_val == NULL) {
    return 1;  // Error
  }
  s21_null_decimal(dest_quotient);
  unsigned long long current_part = 0;

  for (int i = 2; i >= 0; --i) {
    current_part = (current_part << 32) | (unsigned)src->bits[i];
    dest_quotient->bits[i] = (int)(current_part / 10);
    current_part %= 10;
  }
  *remainder_val = (int)current_part;
  return 0;
}

int s21_bankers_round_and_divide_by_10(s21_decimal *value) {
  if (value == NULL) {
    return 1;  // Error
  }
  s21_decimal quotient;
  int remainder;

  _s21_divide_mantissa_by_10_with_remainder(value, &quotient, &remainder);

  if (remainder > 5 ||
      (remainder == 5 && _s21_is_mantissa_lsb_odd(&quotient))) {
    if (_s21_increment_mantissa(&quotient) != 0) {
      return 1;  // Overflow
    }
  }

  *value = quotient;  // Update original value's mantissa
  return 0;
}
