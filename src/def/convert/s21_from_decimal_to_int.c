#include <limits.h>  // INT_MAX, INT_MIN
#include <stddef.h>

#include "../../s21_decimal.h"  // s21_truncate, s21_get_sign, s21_get_scale

/**
 * @brief Converts an s21_decimal to an integer.
 * The fractional part is truncated.
 *
 * @param src The source s21_decimal value.
 * @param dst Pointer to the destination integer.
 * @return 0 on success (OK).
 * @return 1 on conversion error (e.g., dst is NULL, value out of int range,
 *         or s21_truncate error).
 */
int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int return_code = 1;  // Assume error

  if (dst != NULL) {
    s21_decimal truncated_val;
    int truncate_error = s21_truncate(src, &truncated_val);

    if (truncate_error == 0) {  // s21_truncate succeeded
                                // After truncation, scale should be 0.
                                // Higher bits non-zero means number too large.
      if (s21_get_scale(truncated_val) == 0 && truncated_val.bits[1] == 0 &&
          truncated_val.bits[2] == 0) {
        unsigned int mantissa_low = truncated_val.bits[0];
        int sign = s21_get_sign(truncated_val);

        if (sign) {  // Negative number
          if (mantissa_low <=
              ((unsigned int)INT_MAX + 1U)) {  // !!! 5-level !!!
            *dst = -(int)mantissa_low;
            return_code = 0;  // OK
          }  // Else: Overflow, return_code remains 1
        } else {  // Positive number
          if (mantissa_low <= (unsigned int)INT_MAX) {
            *dst = (int)mantissa_low;
            return_code = 0;  // OK
          }  // Else: Overflow, return_code remains 1
        }
      }  // Else: Number too large or scale not 0, return_code remains 1
    }  // Else: s21_truncate failed, return_code remains 1
  }  // Else: dst is NULL, return_code remains 1
  return return_code;
}