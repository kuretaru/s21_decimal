#include <stddef.h>
#include <string.h>

#include "../../s21_decimal.h"
#include "../helper/s21_unsigned_decimal_utils.h"

// Forward declarations of helper functions assumed to exist elsewhere
int s21_unsigned_add(s21_unsigned_decimal value_1, s21_unsigned_decimal value_2,
                     s21_unsigned_decimal *result);
static int s21_unsigned_increment(s21_unsigned_decimal *val);

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (result == NULL) {
    return 1;
  }
  s21_null_decimal(result);

  if (s21_is_mantissa_zero(value_2)) {
    return 3;
  }

  int result_sign = s21_get_sign(value_1) ^ s21_get_sign(value_2);

  if (s21_is_mantissa_zero(value_1)) {
    return 0;
  }

  s21_unsigned_decimal u_dividend, u_divisor, u_quotient, u_remainder;
  s21_unsigned_copy_from_decimal(value_1, &u_dividend);
  s21_unsigned_copy_from_decimal(value_2, &u_divisor);

  int scale_diff = s21_get_scale(value_1) - s21_get_scale(value_2);

  s21_unsigned_long_division(u_dividend, u_divisor, &u_quotient, &u_remainder);

  int result_scale = 0;

  for (int i = 0; i < 29 && !s21_unsigned_is_zero(u_remainder); ++i) {
    // --- FIX START: Robust overflow prevention ---
    // Check if multiplying the current quotient by 10 would overflow the
    // 256-bit intermediate type. If it would, we cannot generate more digits.
    s21_unsigned_decimal temp_q = u_quotient;
    if (s21_unsigned_multiply_by_10(&temp_q) != 0) {
      break;  // Stop before the real quotient wraps around.
    }
    // --- FIX END ---

    // It is safe to multiply now.
    s21_unsigned_multiply_by_10(&u_quotient);
    s21_unsigned_multiply_by_10(&u_remainder);
    result_scale++;

    s21_unsigned_decimal u_digit, u_new_remainder;
    s21_unsigned_long_division(u_remainder, u_divisor, &u_digit,
                               &u_new_remainder);

    // Also check for the extreme edge case of addition causing an overflow.
    if (s21_unsigned_add(u_quotient, u_digit, &u_quotient) != 0) {
      // Force quotient to max value to signal a definitive overflow
      memset(u_quotient.bits, 0xFF, sizeof(u_quotient.bits));
      break;
    }
    u_remainder = u_new_remainder;
  }

  result_scale += scale_diff;

  int last_digit = 0;
  // This normalization loop correctly handles a u_quotient that is too large
  // for a 96-bit decimal, as long as it hasn't wrapped around.
  while (result_scale > 28 || !s21_unsigned_fits_in_decimal(u_quotient)) {
    if (result_scale <= 0) {
      return result_sign ? 2 : 1;
    }
    s21_unsigned_divide_by_10(&u_quotient, &last_digit);
    result_scale--;
  }

  // Banker's rounding
  if (last_digit > 5 || (last_digit == 5 && (u_quotient.bits[0] & 1))) {
    s21_unsigned_increment(&u_quotient);
  }

  // Final check for overflow after rounding
  if (result_scale < 0 || result_scale > 28 ||
      !s21_unsigned_fits_in_decimal(u_quotient)) {
    return result_sign ? 2 : 1;
  }

  s21_unsigned_copy_to_decimal(u_quotient, result);

  if (s21_is_mantissa_zero(*result)) {
    s21_null_decimal(result);
  } else {
    s21_set_scale(result, result_scale);
    s21_set_sign(result, result_sign);
  }

  return 0;
}

static int s21_unsigned_increment(s21_unsigned_decimal *val) {
  unsigned long long carry = 1;
  for (int i = 0; i < 8 && carry > 0; i++) {
    unsigned long long current = val->bits[i];
    current += carry;
    val->bits[i] = (unsigned int)current;
    carry = current >> 32;
  }
  return carry != 0;
}